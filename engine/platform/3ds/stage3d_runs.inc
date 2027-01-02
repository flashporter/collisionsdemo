/* PARTS OF A LARGE MESH THAT THE VIEW DOES NOT SHOW ARE NOT DRAWN (CitroGX src/bounds.cpp, Painter::clusters; PR #401).
   Enabled by default; define PORT_S3D_NO_CULL_RUNS to disable for comparison.

   Away3D culls meshes that are wholly outside the view, but a hall or landscape that is one mesh is still drawn whole,
   so the PICA200 runs the vertex program for every off-screen vertex. Here static meshes >= 12 triangles get AABB boxes
   in runs of 96 triangles (1 single whole-mesh box for 12..96 tris; multiple spatial patches for larger meshes, which
   pair tightly with s3d_optimize_ibo_vcache). Runs outside the view are skipped, and adjacent visible runs merge into
   one draw (at most 16 spans per mesh).

   Used only where the vertex program computes op = va0 through one or two constant matrices (s3d_runs_program).
   Skins, MD2 morphs and other custom vertex programs are drawn whole. */

enum { S3D_RUN = 96 * 3, S3D_RUN_MAX = 512, S3D_RUNS_LEAST = 12 * 3, S3D_RUN_MESHES = 256,
	S3D_RUN_WORK = 32768 /* indices read in one picture */, S3D_RUN_SPANS = 10 /* draws made from one */,
	S3D_RUN_SPLIT_TRIS = 960 /* min invisible tris to justify an extra ~58 us draw call */ };

typedef struct {
	uint32_t id; /* 0: a free place */
	uint32_t corners, cornerLen, indices; /* the buffers, by the stamps of what they were filled with */
	int count, done; /* indices, and how many of them have their box */
	uint16_t runSize; /* indices per run (multiple of 3, or 12 when lodIbo != NULL) */
	uint8_t off, stride;
	uint8_t seen; /* pictures with these buffers, up to 3 */
	const uint16_t *lodIbo; /* optional half-density spatially-ordered IBO for disconnected micro-triangle clouds */
	uint32_t lastFrame;
	float whole[6]; /* union AABB (centre, half) of all runs for O(1) whole-mesh accept/reject */
	float (*box)[6]; /* centre, half */
} S3DRuns;
static S3DRuns s3dRuns[S3D_RUN_MESHES];
static uint32_t s3dRunsId, s3dRunsFrame;
static int s3dRunsWork;
static float s3dClipShift[3]; /* what the program's end adds: x += [0] * (w + [1]), y += [2] * w (c95) */
static uint32_t s3dRunsLeftOut, s3dRunsAll; /* triangles */

/* the place of a corner as the program computes it; -> how many matrices, their first constants in `at`; 0: another way */
static int s3d_runs_program(const S3DAgalIn *ins, int n, uint8_t at[2])
{
	struct { int8_t matrices; uint8_t at[2]; } is[17]; /* of the temps, then of op; -1: something else */
	for (int i = 0; i < 17; i++) {
		is[i].matrices = -1;
	}
	for (int i = 0; i < n; i++) {
		const S3DAgalIn *in = &ins[i];
		if ((in->opcode >= AGAL_IFE && in->opcode <= AGAL_EIF) || in->rel[0]) {
			return 0;
		}
		const int to = !in->hasDest ? -1 : in->dstType == AGAL_REG_OUTPUT ? 16 : in->dstType == AGAL_REG_TEMP && in->dstIndex < 16 ? in->dstIndex : -1;
		if (to < 0) {
			continue;
		}
		int matrices = -1;
		uint8_t from[2] = {0, 0};
		if ((in->opcode == AGAL_MOV || in->opcode == AGAL_M44) && (in->dstMask & 15) == 15 && in->srcSwz[0] == 0xE4 && !in->rel[1]) {
			if (in->srcType[0] == AGAL_REG_ATTRIBUTE && in->srcIndex[0] == 0) {
				matrices = 0;
			} else if (in->srcType[0] == AGAL_REG_TEMP && in->srcIndex[0] < 16) {
				matrices = is[in->srcIndex[0]].matrices;
				memcpy(from, is[in->srcIndex[0]].at, 2);
			}
			if (in->opcode == AGAL_M44 && matrices >= 0) {
				if (matrices < 2 && in->srcType[1] == AGAL_REG_CONSTANT && in->srcSwz[1] == 0xE4 && !in->rel[2]) {
					from[matrices++] = in->srcIndex[1];
				} else {
					matrices = -1;
				}
			}
		}
		is[to].matrices = (int8_t)matrices;
		memcpy(is[to].at, from, 2);
	}
	memcpy(at, is[16].at, 2);
	return is[16].matrices > 0 ? is[16].matrices : 0;
}

/* the boxes of the runs from `done` on, as far as this picture's work goes; false: an index leads past the corners */
static bool s3d_runs_boxes(S3DRuns *m, const float *corners, const uint16_t *indices)
{
	const int runSize = (int)m->runSize;
	while (m->done < m->count && s3dRunsWork < S3D_RUN_WORK) {
		const int end = m->done + runSize < m->count ? m->done + runSize : m->count;
		float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
		for (int i = m->done; i < end; i++) {
			const uint32_t at = (uint32_t)indices[i] * m->stride + m->off;
			if (at + 3 > m->cornerLen) {
				return false;
			}
			for (int k = 0; k < 3; k++) {
				const float v = corners[at + (uint32_t)k];
				if (!(v > -1e18f && v < 1e18f)) {
					return false;
				}
				lo[k] = v < lo[k] ? v : lo[k];
				hi[k] = v > hi[k] ? v : hi[k];
			}
		}
		float *box = m->box[m->done / runSize];
		for (int k = 0; k < 3; k++) {
			box[k] = 0.5f * (lo[k] + hi[k]);
			box[k + 3] = (hi[k] - lo[k]) * 0.5001f;
		}
		s3dRunsWork += end - m->done;
		m->done = end;
	}
	if (m->done == m->count) {
		const int nRuns = (m->count + runSize - 1) / runSize;
		float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
		for (int r = 0; r < nRuns; r++) {
			for (int k = 0; k < 3; k++) {
				float a = m->box[r][k] - m->box[r][k + 3];
				float b = m->box[r][k] + m->box[r][k + 3];
				if (a < lo[k]) {
					lo[k] = a;
				}
				if (b > hi[k]) {
					hi[k] = b;
				}
			}
		}
		for (int k = 0; k < 3; k++) {
			m->whole[k] = 0.5f * (lo[k] + hi[k]);
			m->whole[k + 3] = (hi[k] - lo[k]) * 0.5f;
		}
	}
	return true;
}

/* a draw is recorded: the id of its runs, 0 when it has none (yet) */
static uint32_t s3d_runs_record(const S3DVProg *vp, const S3DBuf *corners, const void *cornersAt, int off, int stride, int format,
	const S3DBuf *indices, const uint16_t *indicesAt, int count)
{
	if (s3dRunsFrame != renderFrame) {
		s3dRunsFrame = renderFrame;
		s3dRunsWork = 0;
	}
	if (vp->posMatrices == 0 || (vp->flags & (S3D_VPROG_SKYBOX | S3D_VPROG_BLUR_X | S3D_VPROG_BLUR_Y)) != 0 || corners == NULL ||
		indices == NULL || count < S3D_RUNS_LEAST || count % 3 != 0 || format != 3 || stride < 3) {
		return 0;
	}
	S3DRuns *m = NULL, *room = NULL;
	for (int i = 0; i < S3D_RUN_MESHES; i++) {
		S3DRuns *r = &s3dRuns[i];
		if (r->id != 0 && r->corners == corners->stamp && r->indices == indices->stamp && r->count == count &&
			r->off == off && r->stride == stride) {
			m = r;
			break;
		}
		/* (what was drawn in the last picture may be in the queue still) */
		if ((r->id == 0 || renderFrame - r->lastFrame > 1) && (room == NULL || (room->id != 0 && (r->id == 0 || r->lastFrame < room->lastFrame)))) {
			room = r;
		}
	}
	if (m == NULL) {
		if (room == NULL) {
			return 0;
		}
		free(room->box);
		memset(room, 0, sizeof *room);
		s3dRunsId += s3dRunsId == UINT32_MAX ? 2 : 1;
		room->id = s3dRunsId;
		room->corners = corners->stamp, room->cornerLen = corners->len, room->indices = indices->stamp;
		room->count = count, room->off = (uint8_t)off, room->stride = (uint8_t)stride;
		int runSize = S3D_RUN;
		if ((count + runSize - 1) / runSize > S3D_RUN_MAX) {
			int trisPerRun = ((count / 3) + S3D_RUN_MAX - 1) / S3D_RUN_MAX;
			runSize = trisPerRun * 3;
		}
		if (indices->cloudLod && (runSize % 12) != 0) {
			runSize = ((runSize + 11) / 12) * 12;
		}
		room->runSize = (uint16_t)(runSize > 65532 ? 65532 : runSize);
		room->lodIbo = (indices->cloudLod && indices->alt != NULL && (count % 12) == 0) ? (const uint16_t *)indices->alt : NULL;
		room->seen = 1, room->lastFrame = renderFrame;
		return 0; /* (a mesh that changes in every picture costs no more than this) */
	}
	if (m->lastFrame != renderFrame) {
		m->lastFrame = renderFrame;
		m->seen += m->seen < 3;
	}
	if (m->seen < 3 || m->done < 0) {
		return 0;
	}
	if (m->done < count) {
		if (m->box == NULL) {
			const int runSize = (int)m->runSize;
			m->box = malloc((size_t)((count + runSize - 1) / runSize) * sizeof *m->box);
		}
		if (m->box == NULL || !s3d_runs_boxes(m, (const float *)cornersAt, indicesAt)) {
			m->done = -1; /* (never again) */
			return 0;
		}
	}
	return m->done == count ? m->id : 0;
}

/* the view's sides in the space of the corners: outside is plane . (x, y, z, 1) < 0. `slack`: the unit counts with 16 bits, so that
   a corner may land a little inside. The far side stays out: a sky is drawn right at it */
static bool s3d_runs_planes(const S3DCmd *c, float m[4][4], float plane[5][4], float slack[5][4])
{
	float size[4][4];
	const int first = c->vprog->posAt[0], second = c->vprog->posAt[1], two = c->vprog->posMatrices == 2;
	if (first + 4 > c->vconstCount || (two && second + 4 > c->vconstCount)) {
		return false;
	}
	const float *a = &c->vconst[first * 4], *b = two ? &c->vconst[second * 4] : NULL;
	for (int row = 0; row < 4; row++) {
		for (int k = 0; k < 4; k++) {
			m[row][k] = b == NULL ? a[row * 4 + k] : 0;
			size[row][k] = fabsf(m[row][k]);
			for (int j = 0; b != NULL && j < 4; j++) {
				m[row][k] += b[row * 4 + j] * a[j * 4 + k];
				size[row][k] += fabsf(b[row * 4 + j] * a[j * 4 + k]);
			}
		}
	}
	for (int k = 0; k < 4; k++) {
		const float one = k == 3 ? 1.0f : 0.0f, w = m[3][k];
		const float x = m[0][k] + s3dClipShift[0] * (w + s3dClipShift[1] * one), y = m[1][k] + s3dClipShift[2] * w;
		const float sizeX = size[3][k] + size[0][k] + fabsf(s3dClipShift[0]) * (size[3][k] + fabsf(s3dClipShift[1]) * one);
		const float sizeY = size[3][k] + size[1][k] + fabsf(s3dClipShift[2]) * size[3][k];
		plane[0][k] = w + x, plane[1][k] = w - x, plane[2][k] = w + y, plane[3][k] = w - y, plane[4][k] = m[2][k];
		slack[0][k] = slack[1][k] = sizeX * 2e-4f, slack[2][k] = slack[3][k] = sizeY * 2e-4f, slack[4][k] = (size[2][k] + size[3][k]) * 2e-4f;
	}
	return true;
}

static bool s3d_runs_outside(const float plane[5][4], const float slack[5][4], const float box[6])
{
	for (int p = 0; p < 5; p++) {
		float middle = plane[p][3], reach = slack[p][3];
		for (int k = 0; k < 3; k++) {
			middle += plane[p][k] * box[k];
			reach += fabsf(plane[p][k]) * box[k + 3] + slack[p][k] * (fabsf(box[k]) + box[k + 3]);
		}
		if (middle < -reach) { /* (false for a constant that is not a number) */
			return true;
		}
	}
	return false;
}

static bool s3d_runs_inside(const float plane[5][4], const float slack[5][4], const float box[6])
{
	for (int p = 0; p < 5; p++) {
		float middle = plane[p][3], reach = slack[p][3];
		for (int k = 0; k < 3; k++) {
			middle += plane[p][k] * box[k];
			reach += fabsf(plane[p][k]) * box[k + 3] + slack[p][k] * (fabsf(box[k]) + box[k + 3]);
		}
		if (!(middle > reach)) {
			return false;
		}
	}
	return true;
}

/* Projected 400x240 screen-space pixel area of an AABB; returns 1e9f if straddling the near plane. */
static float s3d_box_screen_area(const float m[4][4], const float box[6])
{
	float minX = 1.0f, maxX = -1.0f, minY = 1.0f, maxY = -1.0f;
	for (int i = 0; i < 8; i++) {
		float x = box[0] + ((i & 1) ? box[3] : -box[3]);
		float y = box[1] + ((i & 2) ? box[4] : -box[4]);
		float z = box[2] + ((i & 4) ? box[5] : -box[5]);
		float w = m[3][0] * x + m[3][1] * y + m[3][2] * z + m[3][3];
		if (!(w > 0.001f)) {
			return 1e9f;
		}
		float invW = 1.0f / w;
		float sx = (m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3]) * invW;
		float sy = (m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3]) * invW;
		if (sx < minX) {
			minX = sx;
		}
		if (sx > maxX) {
			maxX = sx;
		}
		if (sy < minY) {
			minY = sy;
		}
		if (sy > maxY) {
			maxY = sy;
		}
	}
	if (minX < -1.0f) { minX = -1.0f; }
	if (maxX > 1.0f) { maxX = 1.0f; }
	if (minY < -1.0f) { minY = -1.0f; }
	if (maxY > 1.0f) { maxY = 1.0f; }
	if (maxX <= minX || maxY <= minY) {
		return 0.0f;
	}
	return (maxX - minX) * 200.0f * (maxY - minY) * 120.0f;
}

/* Emit only the visible spans of c->ibo; returns the number of indices actually submitted (0 if wholly culled).
 * Whole-mesh AABB tests skip the per-run scan when wholly inside or wholly outside. Leading/trailing invisible
 * runs are always trimmed for free (0 extra draws); interior gaps only split into an extra draw call when at
 * least S3D_RUN_SPLIT_TRIS (1536) invisible triangles outweigh the ~58 us PICA200 per-draw overhead. */
static int s3d_runs_draw(const S3DCmd *c)
{
	const S3DRuns *m = NULL;
	for (int i = 0; c->runs != 0 && m == NULL && i < S3D_RUN_MESHES; i++) {
		m = s3dRuns[i].id == c->runs ? &s3dRuns[i] : NULL;
	}
	float m44[4][4], plane[5][4], slack[5][4];
	if (m == NULL || m->count != c->idxCount || !s3d_runs_planes(c, m44, plane, slack)) {
		C3D_DrawElements(GPU_TRIANGLES, c->idxCount, C3D_UNSIGNED_SHORT, c->ibo);
		return c->idxCount;
	}
	if (s3d_runs_outside(plane, slack, m->whole)) {
		s3dRunsAll += (uint32_t)m->count / 3;
		s3dRunsLeftOut += (uint32_t)m->count / 3;
		return 0;
	}
	bool useLod2 = false;
	if (m->lodIbo != NULL) {
		float area = s3d_box_screen_area(m44, m->whole);
		if (area > 0.0f && area < 28000.0f && (float)(m->count / 3) > area * 0.85f) {
			useLod2 = true;
		}
	}
	const uint16_t *drawIbo = useLod2 ? m->lodIbo : c->ibo;
	if (s3d_runs_inside(plane, slack, m->whole)) {
		int drawCount = useLod2 ? (m->count >> 1) : c->idxCount;
		C3D_DrawElements(GPU_TRIANGLES, drawCount, C3D_UNSIGNED_SHORT, drawIbo);
		s3dRunsAll += (uint32_t)m->count / 3;
		s3dRunsLeftOut += (uint32_t)(m->count - drawCount) / 3;
		return drawCount;
	}
	const int runSize = (int)m->runSize;
	const int nRuns = runSize > 0 ? (m->count + runSize - 1) / runSize : 0;
	int firstVis = -1, lastVis = -1;
	uint8_t vis[S3D_RUN_MAX];
	if (nRuns <= 0 || nRuns > (int)(sizeof vis)) {
		int drawCount = useLod2 ? (m->count >> 1) : c->idxCount;
		C3D_DrawElements(GPU_TRIANGLES, drawCount, C3D_UNSIGNED_SHORT, drawIbo);
		return drawCount;
	}
	for (int r = 0; r < nRuns; r++) {
		vis[r] = !s3d_runs_outside(plane, slack, m->box[r]);
		if (vis[r]) {
			if (firstVis < 0) {
				firstVis = r;
			}
			lastVis = r;
		}
	}
	if (firstVis < 0) {
		s3dRunsAll += (uint32_t)m->count / 3;
		s3dRunsLeftOut += (uint32_t)m->count / 3;
		return 0;
	}
	const int trisPerRun = runSize / 3;
	int drawn = 0, spans = 0;
	int spanStart = firstVis;
	int r = firstVis;
	while (r <= lastVis) {
		if (!vis[r]) {
			int gapStart = r;
			while (r <= lastVis && !vis[r]) {
				r++;
			}
			int gapRuns = r - gapStart;
			if (gapRuns * trisPerRun >= S3D_RUN_SPLIT_TRIS && spans < S3D_RUN_SPANS - 1) {
				int from = spanStart * runSize;
				int to = gapStart * runSize;
				if (to > m->count) {
					to = m->count;
				}
				if (useLod2) {
					from >>= 1;
					to >>= 1;
				}
				if (to > from) {
					C3D_DrawElements(GPU_TRIANGLES, to - from, C3D_UNSIGNED_SHORT, drawIbo + from);
					drawn += to - from;
					spans++;
				}
				spanStart = r;
			}
		} else {
			r++;
		}
	}
	{
		int from = spanStart * runSize;
		int to = (lastVis + 1) * runSize;
		if (to > m->count) {
			to = m->count;
		}
		if (useLod2) {
			from >>= 1;
			to >>= 1;
		}
		if (to > from) {
			C3D_DrawElements(GPU_TRIANGLES, to - from, C3D_UNSIGNED_SHORT, drawIbo + from);
			drawn += to - from;
		}
	}
	s3dRunsAll += (uint32_t)m->count / 3;
	s3dRunsLeftOut += (uint32_t)(m->count - drawn) / 3;
	return drawn;
}

/* once in 600 pictures: how much it was */
static void s3d_runs_note(void)
{
	static uint32_t since;
	if (renderFrame - since >= 600) {
		if (s3dRunsAll != 0) {
			pica_note("Stage3D PICA: %lu of %lu triangles in large meshes were outside the view and not drawn", (unsigned long)s3dRunsLeftOut,
				(unsigned long)s3dRunsAll);
		}
		since = renderFrame;
		s3dRunsAll = s3dRunsLeftOut = 0;
	}
}

static void s3d_runs_free(void)
{
	for (int i = 0; i < S3D_RUN_MESHES; i++) {
		free(s3dRuns[i].box);
	}
	memset(s3dRuns, 0, sizeof s3dRuns);
}
