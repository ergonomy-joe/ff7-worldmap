/*
	Final Fantasy VII
	(c) 1997 Square
	decompiled by ergonomy_joe in 2018
*/
#ifndef __FF7_MACROS_H__
#define __FF7_MACROS_H__

//====---- some macros for declaration(padding) ----====
#define DECL_bool(a) bool a; char pad_ ## a[3]
#define DECL_char(a) char a; char pad_ ## a[3]
#define DECL_unsigned_char(a) unsigned char a; char pad_ ## a[3]
#define DECL_short(a) short a; char pad_ ## a[2]
#define DECL_unsigned_short(a) unsigned short a; char pad_ ## a[2]
#define DECL_struct_MATRIX(a) struct MATRIX a; char pad_ ## a[2]
//====---- ----====
#define BIT(a) ((unsigned)(1L<<(a)))
//====---- ----====
#define ALIGN(base, algn) (((unsigned)(base) + (algn) - 1) & ~((algn) - 1))
//====---- ----====
#define RELEASE(x) if(x) { (x)->Release(); (x) = 0; }
//====---- ----====
#define FKMB(t, p, o) (*(t *)((char *)p + o))
//====---- ----====
#define SWAP(a,b,t) ((t) = (a),(a) = (b), (b) = (t))
//====---- ----====
//fast float to integer conversion
#define fFloat2Int(d, s) __asm FLD s __asm FISTP d
//====---- ----====
#define FIX_DIV(a,b) (((a)<<0xc)/(b))
#define FIX_MUL(a,b) (((a)*(b))>>0xc)
////////////////////////////////////////
#define MK_VERTEX_NOTEXTURE_0(p, idx, _x, _y, _z, col) {       \
	struct t_dx_rend_vertex_20 *vx = &(p->f_70.asVertex[idx]); \
	vx->x = _x;                                                \
	vx->y = _y;                                                \
	vx->z = _z;                                                \
	vx->color.bgra = col;                                      \
}

#define MK_VERTEX_NOTEXTURE_1(p, idx, _x, _y, _z, _rhw, col) { \
	struct t_dx_rend_vertex_20 *vx = &(p->f_70.asVertex[idx]); \
	vx->x = _x;                                                \
	vx->y = _y;                                                \
	vx->z = _z;                                                \
	vx->rhw = _rhw;                                            \
	vx->color.bgra = col;                                      \
}

#define MK_VERTEX_0(p, idx, _x, _y, _z, _rhw, col, tx, ty) {   \
	struct t_dx_rend_vertex_20 *vx = &(p->f_70.asVertex[idx]); \
	vx->x = _x;                                                \
	vx->y = _y;                                                \
	vx->z = _z;                                                \
	vx->rhw = _rhw;                                            \
	vx->color.bgra = col;                                      \
	vx->tu = tx;                                               \
	vx->tv = ty;                                               \
}

#define MK_VERTEX_NOTEXTURE(p, idx, _x, _y, _z, _rhw, col, sp) { \
	struct t_dx_rend_vertex_20 *vx = &(p->f_70.asVertex[idx]);   \
	vx->x = _x;                                                  \
	vx->y = _y;                                                  \
	vx->z = _z;                                                  \
	vx->rhw = _rhw;                                              \
	vx->color.bgra = col;                                        \
	vx->specular = sp;                                           \
}

#define MK_VERTEX(p, idx, _x, _y, _z, _rhw, col, sp, tx, ty) { \
	struct t_dx_rend_vertex_20 *vx = &(p->f_70.asVertex[idx]); \
	vx->x = _x;                                                \
	vx->y = _y;                                                \
	vx->z = _z;                                                \
	vx->rhw = _rhw;                                            \
	vx->color.bgra = col;                                      \
	vx->specular = sp;                                         \
	vx->tu = tx;                                               \
	vx->tv = ty;                                               \
}

#define MK_VERTEX_NOTEX_F4(pF4, col, idx, p) {                                                   \
	float fRHW = 1.0f / (pF4)->w;                                                                \
	MK_VERTEX_NOTEXTURE_1(p, idx, (pF4)->x * fRHW, (pF4)->y * fRHW, (pF4)->z * fRHW, fRHW, col); \
}

#define MK_VERTEX_0_F4(pF4, col, tx, ty, idx, p) {                                             \
	float fRHW = 1.0f / (pF4)->w;                                                              \
	MK_VERTEX_0(p, idx, (pF4)->x * fRHW, (pF4)->y * fRHW, (pF4)->z * fRHW, fRHW, col, tx, ty); \
}

#define MK_QUAD_2D_NOTEXTURE(x, y, w, h, z, rhw, col, sp, p) \
	MK_VERTEX_NOTEXTURE(p, 0, x,     y,     z, rhw, col, sp) \
	MK_VERTEX_NOTEXTURE(p, 1, x,     y + h, z, rhw, col, sp) \
	MK_VERTEX_NOTEXTURE(p, 2, x + w, y,     z, rhw, col, sp) \
	MK_VERTEX_NOTEXTURE(p, 3, x + w, y + h, z, rhw, col, sp)

#define MK_QUAD_2D(x, y, w, h, z, rhw, col, sp, tx, ty, tw, th, p)   \
	MK_VERTEX(p, 0, x,     y,     z, rhw, col, sp, tx,      ty     ) \
	MK_VERTEX(p, 1, x,     y + h, z, rhw, col, sp, tx,      ty + th) \
	MK_VERTEX(p, 2, x + w, y,     z, rhw, col, sp, tx + tw, ty     ) \
	MK_VERTEX(p, 3, x + w, y + h, z, rhw, col, sp, tx + tw, ty + th)

#define NEXT_POLYGON(p) (p)->f_70.asUnsignedChar += (p)->f_40

#define NEXT_POLYGON_PAL(p)                \
	(p)->f_70.asUnsignedChar += (p)->f_40, \
	(p)->lpbCurPalette ++

//NOTE: the fact that there is not () around pal
// on the second line is very important
#define SET_PALETTE(p,pal)         \
	*((p)->lpbCurPalette) = (unsigned char)pal, \
	(p)->dwLastPalette = (pal)
////////////////////////////////////////
#define DX_DRAWPRIMITIVE_BIS(hr, lpd3dd2, pt, vtd, lpvt, vtcnt, flgs, app_ignored) \
	do { \
		hr = lpd3dd2->DrawPrimitive(pt, vtd, lpvt, vtcnt, flgs); \
		switch(hr) { \
			case D3D_OK: break; \
			case DDERR_WASSTILLDRAWING: /*C_006A479C(1, app); */break; \
			default: \
				dx_dbg_Try(hr, __FILE__, __LINE__); \
				hr = D3D_OK; \
		} \
	} while(hr != D3D_OK);
////////////////////////////////////////
#define DX_DRAWPRIMITIVE(hr, lpd3dd2, pt, vtd, lpvt, vtcnt, flgs, app) \
	do { \
		hr = lpd3dd2->DrawPrimitive(pt, vtd, lpvt, vtcnt, flgs); \
		switch(hr) { \
			case D3D_OK: break; \
			case DDERR_WASSTILLDRAWING: C_006A479C(1, app); break; \
			default: \
				dx_dbg_Try(hr, __FILE__, __LINE__); \
				hr = D3D_OK; \
		} \
	} while(hr != D3D_OK);
////////////////////////////////////////
#define DX_DRAWINDEXEDPRIMITIVE(hr, lpd3dd2, pt, vtd, lpvt, vtcnt, lpind, indcnt, flgs, app) \
	do { \
		hr = lpd3dd2->DrawIndexedPrimitive(pt, vtd, lpvt, vtcnt, lpind, indcnt, flgs); \
		switch(hr) { \
			case D3D_OK: break; \
			case DDERR_WASSTILLDRAWING: C_006A479C(1, app); break; \
			default: \
				dx_dbg_Try(hr, __FILE__, __LINE__); \
				hr = D3D_OK; \
		} \
	} while(hr != D3D_OK);
////////////////////////////////////////
#define DX_DRAWINDEXEDPRIMITIVE_BIS(hr, lpd3dd2, pt, vtd, lpvt, vtcnt, lpind, indcnt, flgs, app) \
	do { \
		hr = lpd3dd2->DrawIndexedPrimitive(pt, vtd, lpvt, vtcnt, lpind, indcnt, flgs); \
		if(hr == D3D_OK) \
			break; \
		if(hr == DDERR_WASSTILLDRAWING) { \
			C_006A479C(1, app); \
		} else { \
			dx_dbg_Try(hr, __FILE__, __LINE__); \
			hr = D3D_OK; \
		} \
	} while(hr != D3D_OK);
////////////////////////////////////////

#endif
