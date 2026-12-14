#ifndef __DUIRENDER_H__
#define __DUIRENDER_H__

#pragma once

#if defined(DuiPlatform_SDL)
#include "DUIRender/IDuiCanvas.h"
#endif

/////////////////////////////////////////////////////////////////////////////////////
class XUI_API CDUIRenderClip
{
public:
	~CDUIRenderClip();
	HDC									m_hDC = NULL;
	HRGN								m_hRgn = NULL;
	HRGN								m_hOldRgn = NULL;

	void GenerateClip(HDC hDC, RECT rcPaint);
	void GenerateRoundClip(HDC hDC, RECT rcPaint, RECT rcItem, int width, int height);
	void GenerateEllipseClip(HDC hDC, RECT rcPaint, RECT rcItem);
};

/////////////////////////////////////////////////////////////////////////////////////
//
class XUI_API CDUIRenderEngine
{
public:
	//draw argb
	static void DrawImage(HDC hDC, HBITMAP hBitmap, const CDUIRect &rcItem, const CDUIRect &rcPaint, const CDUIRect &rcBmpPart, const CDUIRect &rcCorner,
		BYTE cbAlpha = 255, bool bAlpha = false, bool bCornerHole = false, bool bTiledX = false, bool bTiledY = false, const CDUIRect &rcRound = {}, enDuiRoundType RoundType = Round_Normal);
	static void DrawImage(HDC hDC, Gdiplus::Bitmap *pBmp, const CDUIRect &rcItem, const CDUIRect &rcPaint, const CDUIRect &rcBmpPart, const CDUIRect &rcCorner,
		bool bCornerHole = false, bool bTiledX = false, bool bTiledY = false, const CDUIRect &rcRound = {}, enDuiRoundType RoundType = Round_Normal);
	static void DrawImage(HDC hDC, Gdiplus::Bitmap *pBmp, const CDUIRect &rcItem, const CDUIRect &rcRound = {}, enDuiRoundType RoundType = Round_Normal);
	static void DrawImage(HDC hDC, Gdiplus::Bitmap *pBmp, const CDUIRect &rcItem, Gdiplus::REAL fAngle);
	static void DrawLine(HDC hDC, const CDUIRect &rcItem, int nLineSize, Gdiplus::ARGB dwPenColor, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void DrawRect(HDC hDC, const CDUIRect &rcItem, int nLineSize, Gdiplus::ARGB dwPenColor, CDUISize szBreakTop = {}, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void DrawPath(HDC hDC, const std::vector<CDUIPoint> &vecPtList, int nLineSize, Gdiplus::ARGB dwPenColor, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void DrawRound(HDC hDC, const CDUIRect &rcItem, const CDUIRect &rcRound, int nLineSize, Gdiplus::ARGB dwPenColor);
	static void DrawRoundRect(HDC hDC, const CDUIRect &rcItem, const CDUIRect &rcRound, int nLineSize, Gdiplus::ARGB dwPenColor, CDUISize szBreakTop = {});
	static void DrawParallelogram(HDC hDC, const CDUIRect &rcItem, int nLineSize, Gdiplus::ARGB dwPenColor, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void DrawRhomb(HDC hDC, const CDUIRect &rcItem, int nLineSize, Gdiplus::ARGB dwPenColor, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void DrawEllipse(HDC hDC, const CDUIRect &rcItem, int nLineSize, Gdiplus::ARGB dwPenColor, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void DrawArc(HDC hDC, const CDUIRect &rcItem, int nLineSize, Gdiplus::ARGB dwPenColor, float fStartAngle, float fSweepAngle, enDuiLineStyle LineStyle = LineStyle_Solid);
	static void FillRect(HDC hDC, const CDUIRect &rcItem, Gdiplus::ARGB dwColor, Gdiplus::ARGB dwColorGradient = 0);
	static void FillRoundRect(HDC hDC, const CDUIRect &rcItem, const CDUIRect &rcRound, int nLineSize, Gdiplus::ARGB dwColor, Gdiplus::ARGB dwColorGradient = 0);
	static void FillParallelogram(HDC hDC, const CDUIRect &rcItem, Gdiplus::ARGB dwColor, Gdiplus::ARGB dwColorGradient = 0);
	static void FillRhomb(HDC hDC, const CDUIRect &rcItem, Gdiplus::ARGB dwColor, Gdiplus::ARGB dwColorGradient = 0);
	static void FillEllipse(HDC hDC, const CDUIRect &rcItem, Gdiplus::ARGB dwColor, Gdiplus::ARGB dwColorGradient = 0);

	//draw text
	static void DrawText(HDC hDC, HFONT hFont, CDUIRect &rcItem, LPCTSTR lpszText, Gdiplus::ARGB dwTextColor, UINT dwTextStyle, bool bGdiplusRender = false, Gdiplus::TextRenderingHint RenderType = Gdiplus::TextRenderingHintSystemDefault, bool bCeilFloat = true, bool bShadow = false);
	static void DrawRichText(HDC hDC, CDUIRect &rcItem, const tagDuiRichText &RichText, bool bGdiplusRender = false, Gdiplus::TextRenderingHint RenderType = Gdiplus::TextRenderingHintSystemDefault, int nLineSpace = 0, bool bShadow = false);
	static void DrawRichText(HDC hDC, CDUIRect &rcItem, const MapLineVecDuiRichTextDraw &mapLineVecRichTextDraw, UINT dwTextStyle, bool bGdiplusRender = false, Gdiplus::TextRenderingHint RenderType = Gdiplus::TextRenderingHintSystemDefault, bool bShadow = false);
	static SIZE GetTextSize(HDC hDC, HFONT hFont, LPCTSTR lpszText, UINT dwTextStyle);
	
	//help
	static void RGBToHSV(IN Gdiplus::ARGB dwColor, OUT float *pH, OUT float *pS, OUT float *pV);
	static Gdiplus::ARGB HSVToRGB(float H, float S, float V, BYTE cbAlpha = 255);
	static Gdiplus::ARGB AdjustColor(Gdiplus::ARGB dwColor, short H, short S, short V);
	static void AdjustImage(CDUIImageBase *pImageBase, short H, short S, short V);
	static void AdjustImage(HBITMAP hBitmap, Gdiplus::ARGB dwColorSrc, Gdiplus::ARGB dwColorDest);
	static HBITMAP CreateARGB32Bitmap(HDC hDC, int cx, int cy, BYTE** pBits, bool bPositive = true);
	static HBITMAP GenerateBitmap(CDUIControlBase *pControl, const CDUIRect &rcItem, Gdiplus::ARGB dwFilterColor = 0);
	static Gdiplus::Bitmap * GenerateBitmap(const std::vector<BYTE> &vecFileData);
	static Gdiplus::Bitmap * GenerateEllipseBitmap(Gdiplus::Bitmap *pBmp, const CDUISize &szGenerate);
	static Gdiplus::Bitmap * GenerateThumbnail(Gdiplus::Bitmap *pBmp, const CDUISize &szGenerate);

	//************************************
	// Description:	生成图标倒影位图，尺寸由 pBmp 决定，生成“图标区 + 圆点区 + 倒影区”
	// pBmp			: 图标位图（任意格式，内部统一转 32bppARGB，1:1 不缩放，
	//				  其宽高即图标区宽高）
	// fReflectRatio: 倒影高 / 图标高（0.3~0.6 常用），倒影不会超过图标自身高度；
	//				  0 = 不生成倒影，此时返回原图（有圆点则为原图 + 圆点区，无圆点则纯原图拷贝），
	//				  不再返回空图
	// fMaxAlpha	: 倒影最实处（贴图标边的水平中心）的不透明度（0~1）
	// fVertPow		: 垂直衰减指数，1 = 线性，>1 消失更快
	// fSideAlpha	: 两侧包络底限（0~1）。1.0 = 整行均匀（基础镜面）；
	//				  0.35 = 水平中心最深、向两侧递减且边缘保留 35%
	// fSidePow		: 向两侧递减的曲线指数，1 = 线性，>1 中心更集中
	// fDotRadiusRatio: 分离圆点（类似 macOS 的运行指示灯）的半径 / 图标宽度，
	//				  0 = 无圆点（默认）；0.06 = 直径约为宽度的 12%。
	//				  >0 且包含原图时，原图与倒影之间留出圆点占位区域（不再紧挨）
	// dwDotColor	: 圆点颜色（ARGB，含 alpha）；不为 0 才真实渲染圆点，
	//				  为 0 只留出占位区域不渲染
	// bIncludeSource: true = 输出图上方包含原图、下方为倒影（有圆点时中间隔开，
	//				  输出高度 = 图标高 + 圆点占位高 + 倒影高）；
	//				  false = 仅倒影（默认，输出高度 = 倒影高）；
	//				  fReflectRatio = 0 时强制按 true 处理，保证结果不为空
	// 返回: 32bppPARGB 位图，调用方负责 delete；失败返回 nullptr
	//************************************
	static Gdiplus::Bitmap * GenerateReflectionBitmap(Gdiplus::Bitmap *pBmp,
		float fReflectRatio = 0.45f, float fMaxAlpha = 0.45f, float fVertPow = 1.3f, float fSideAlpha = 0.35f, float fSidePow = 1.5f,
		float fDotRadiusRatio = 0.0f, Gdiplus::ARGB dwDotColor = 0xFFF5F5F5, bool bIncludeSource = false);
	static HBITMAP CopyBitmap(HDC hDC, const CDUIRect &rcItem, Gdiplus::ARGB dwFilterColor = 0);
	static HBITMAP CopyBitmap(HBITMAP hBitmap, Gdiplus::ARGB dwFilterColor = 0, bool bDisablePallete = false, float fAlpha = 1.0);
	//bNeedPreMultiplyArgb: 目标标成 PARGB 时是否把读回的非预乘像素真正预乘，
	//默认 false 保持原有渲染；仅往亮色实底合成（如 dock 闪烁图标）时才传 true。
	static Gdiplus::Bitmap * GetAlphaBitmap(HBITMAP hBitmap, bool bPreMultiplyArgb = true, bool bNeedPreMultiplyArgb = false);
	static HBITMAP GetHBITMAP(Gdiplus::Bitmap *pBmp, bool bKeepAlpha = true);
	static bool SaveImage(HBITMAP hBitmap, CMMString strFile);
	static bool SaveImage(Gdiplus::Bitmap *pBmp, CMMString strFile);

	//alpha help
	static void ClearPixel(LPBYTE pBits, int nWidthBitmap, CDUIRect rcClear);
	static void ClearPixelAlpha(LPBYTE pBits, int nWidthBitmap, CDUIRect rcClear);
	static void RestorePixelAlpha(LPBYTE pBits, int nWidthBitmap, CDUIRect rcRestore);
};

//////////////////////////////////////////////////////////////////////////
class XUI_API CDUIMemDC
{
public:
	//************************************
	// Description:	create membitmap size is Width of rcClient, Heigh of rcClient
	// if bCopyBitmap is true, copy hDC from rcDest to membitmap rcDest
	// if bCopyBitmap is true, finaly copy membitmap from rcDest to dc rcDest
	//************************************
	CDUIMemDC(HDC hDC, const CDUIRect rcDest, const CDUIRect rcClient, bool bCopyBitmap = true);

	//************************************
	// Description:	create membitmap size is Width of rcDest, Heigh of rcDest
	// if bCopyBitmap is true, copy hDC from rcDest to membitmap point(0,0)
	// finaly copy membitmap from point(0,0) to dc rcDest
	//************************************
	CDUIMemDC(HDC hDC, const CDUIRect rcDest, bool bCopyBitmap = true);

	virtual ~CDUIMemDC(void);

public:
	operator HDC() const;

	void ResetDC();
	HDC GetSrcHDC();
	HDC GetMemHDC();
	HBITMAP GetMemBitmap();
	LPBYTE GetMemBmpBits();

	CDUIRect GetPaint();
	CDUIRect GetClient();

protected:
	HDC									m_hDC = NULL;
	HDC									m_hMemDC = NULL;

	HBITMAP								m_hBitmap = NULL;
	HBITMAP								m_hOldBitmap = NULL;
	LPBYTE								m_pBmpBits = NULL;

	CDUIRect							m_rcDest;
	CDUIRect							m_rcClient;

	bool								m_bFromStart = false;
	bool								m_bCopyBitmap = true;

private:
	const CDUIMemDC & operator = (CDUIMemDC);
};

//////////////////////////////////////////////////////////////////////////

#endif 
