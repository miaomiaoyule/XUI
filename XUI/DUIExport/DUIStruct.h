#ifndef __DUITHINKSTRUCT_H__
#define __DUITHINKSTRUCT_H__

#pragma once
#pragma pack(1)

//////////////////////////////////////////////////////////////////////////
struct tagDuiFile
{
	enDuiType							DuiType;
	CMMString							strName;
	CMMString							strFile;
};

struct tagDuiExtendZip
{
	CMMString							strFileFull = _T("");
	CMMString							strPassword = _T("");
	HZIPDT								hZip = NULL;		
};

typedef std::vector<tagDuiFile> VecDuiFile;
typedef std::vector<tagDuiExtendZip> VecDuiExtendZip;

//////////////////////////////////////////////////////////////////////////
struct tagDuiTextStyle
{
	std::vector<CMMString>				vecFontResSwitch;
	std::vector<CMMString>				vecColorResSwitch;
	DWORD								dwTextStyle = DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS;

	uint32_t GetID() const;
	bool IsWordBreak()
	{
		return 0 != (dwTextStyle & DT_WORDBREAK);
	}
	bool IsEndEllipsis()
	{
		return 0 != (dwTextStyle & DT_END_ELLIPSIS);
	}
	bool operator == (const tagDuiTextStyle &Right) const
	{
		return dwTextStyle == Right.dwTextStyle
			&& vecFontResSwitch == Right.vecFontResSwitch
			&& vecColorResSwitch == Right.vecColorResSwitch;
	}
};

namespace std
{
	template<> struct hash<tagDuiTextStyle>
	{
		inline uint32_t operator()(const tagDuiTextStyle &TextStyle) const
		{
			CMMString strInfo;
			for (auto &strFontRes : TextStyle.vecFontResSwitch)
			{
				strInfo += strFontRes;
			}
			for (auto &strColorRes : TextStyle.vecColorResSwitch)
			{
				strInfo += strColorRes;
			}

			strInfo += CMMStrHelp::Format(_T("-%d"), (int)TextStyle.dwTextStyle);

			return CMMHash::GetHash(strInfo);
		}
	};
}

inline uint32_t tagDuiTextStyle::GetID() const
{
	return hash<tagDuiTextStyle>()(*this);
}

typedef std::vector<tagDuiTextStyle> VecDuiTextStyle;

//////////////////////////////////////////////////////////////////////////
struct tagDuiRichTextBase
{
	//type
	enDuiRichTextItemType				ItemType = RichTextItem_Text;

	//text
	CMMString							strText;

	//image
	CMMString							strImageResName;
};

struct tagDuiRichTextItem : public tagDuiRichTextBase
{
	//text
	std::vector<CMMString>				vecFontResSwitch;
	std::vector<CMMString>				vecColorResSwitch;

	//image
	int									nAnimateFrameCur = 0;
	int									nAnimateElapseCur = 0;

	tagDuiRichTextItem()
	{
	}
	tagDuiRichTextItem(const tagDuiRichTextBase &Copy)
	{
		operator = (Copy);

		return;
	}
	bool operator == (const tagDuiRichTextItem &Right) const
	{
		return ItemType == Right.ItemType
			&& strText == Right.strText
			&& strImageResName == Right.strImageResName
			&& vecFontResSwitch == Right.vecFontResSwitch
			&& vecColorResSwitch == Right.vecColorResSwitch
			&& nAnimateFrameCur == Right.nAnimateFrameCur
			&& nAnimateElapseCur == Right.nAnimateElapseCur;
	}
	tagDuiRichTextItem & operator = (const tagDuiRichTextBase &Right)
	{
		ItemType = Right.ItemType;
		strText = Right.strText;
		strImageResName = Right.strImageResName;

		return *this;
	}
	bool empty()
	{
		return (RichTextItem_Text == ItemType && strText.empty())
			|| (RichTextItem_Image == ItemType && strImageResName.empty());
	}
};

typedef std::vector<tagDuiRichTextItem> VecDuiRichTextItem;

struct tagDuiRichText
{
	VecDuiRichTextItem					vecRichTextItem;
	DWORD								dwTextStyle = DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS;
	int									nLineLimit = -1;

	uint32_t GetID() const;
	bool IsWordBreak()
	{
		return 0 != (dwTextStyle & DT_WORDBREAK);
	}
	bool IsEndEllipsis()
	{
		return 0 != (dwTextStyle & DT_END_ELLIPSIS);
	}
	operator DWORD() const
	{
		return dwTextStyle;
	}
	bool operator == (const tagDuiRichText &Right) const
	{
		return (DWORD)(*this) == Right.operator DWORD()
			&& nLineLimit == Right.nLineLimit
			&& vecRichTextItem == Right.vecRichTextItem;
	}
};

namespace std
{
	template<> struct hash<tagDuiRichText>
	{
		inline uint32_t operator()(const tagDuiRichText &RichText) const
		{
			CMMString strInfo;
			for (auto &RichTextItem : RichText.vecRichTextItem)
			{
				for (auto &strFontRes : RichTextItem.vecFontResSwitch)
				{
					strInfo += strFontRes;
				}
				for (auto &strColorRes : RichTextItem.vecColorResSwitch)
				{
					strInfo += strColorRes;
				}

				strInfo += CMMStrHelp::Format(_T("-%d-%s-%s"), (int)RichTextItem.ItemType, (LPCTSTR)RichTextItem.strText, (LPCTSTR)RichTextItem.strImageResName);
			}

			strInfo += CMMStrHelp::Format(_T("-%d-%d"), (int)RichText.dwTextStyle, RichText.nLineLimit);

			return CMMHash::GetHash(strInfo);
		}
	};
}

inline uint32_t tagDuiRichText::GetID() const
{
	return hash<tagDuiRichText>()(*this);
}

struct tagDuiRichTextDraw : public tagDuiRichTextItem
{
	//target
	CDUIRect							rcDraw;

	//text
	CDUIFontBase *						pFontBase = NULL;
	Gdiplus::ARGB						dwColor = 0;
};

typedef std::vector<tagDuiRichTextBase> VecDuiRichTextBase;
typedef std::vector<tagDuiRichText> VecDuiRichText;
typedef std::vector<tagDuiRichTextDraw> VecDuiRichTextDraw;
typedef std::map<int, VecDuiRichTextDraw> MapLineVecDuiRichTextDraw;

//////////////////////////////////////////////////////////////////////////
struct tagDuiImageInfo
{
	enDuiImageType						ImageType = DuiImageType_Normal;

	//normal
	Gdiplus::Bitmap *					pBitmap = NULL;
	HBITMAP								hBitmap = NULL;
	LPBYTE								pBits = NULL;
	int									nWidth = 0;
	int									nHeight = 0;
	bool								bAlpha = false;

	//gif
	Gdiplus::Bitmap *					pImageAnimate = NULL;

	//webp
	std::vector<Gdiplus::Bitmap*>		vecImageWebp;

	//gif or webp or animate frame
	int									nFrameCount = 0;
	std::vector<WORD>					vecFrameElapse;
};

struct tagDuiAnimateImageInfo
{
	enDuiAnimateImageType				AnimateImageType = AnimateImage_None;
	int									nFrameCount = 0;
	int									nSequenceFrameSpeed = 0;
	CDUISize							szSequenceFrameSize;
	std::vector<WORD>					vecFrameElapse;
};

typedef std::unordered_map<int, tagDuiImageInfo> MapDuiDpiImageInfo;
typedef std::vector<tagDuiAnimateImageInfo> VecDuiAnimateImageInfo;

//////////////////////////////////////////////////////////////////////////
struct tagDuiImageSection
{
	//image
	std::vector<CMMString>				vecImageResSwitch;

	//dest
	enDuiHorizImageAlignType			HorizImageAlign = HorizImageAlign_None;
	enDuiVertImageAlignType				VertImageAlign = VertImageAlign_None;
	short								nHorizOffset = 0;
	short								nVertOffset = 0;

	//source
	enDuiImageSourceType				ImageSourceType = ImageSource_Normal;
	bool								bPartVert = false;
	BYTE								cbPartAll = 1;
	BYTE								cbPartSel = 1;
	std::unordered_map<WORD, CDUIRect>	mapSourceCustomScale;

	BYTE								cbAlpha = 255;
	Gdiplus::ARGB						dwMask = 0;

	//corner
	CDUIRect							rcCorner;
	bool								bCornerHole = false;

	uint32_t GetID() const;
	bool operator == (const tagDuiImageSection &Right) const
	{
		return vecImageResSwitch == Right.vecImageResSwitch
			&& HorizImageAlign == Right.HorizImageAlign
			&& VertImageAlign == Right.VertImageAlign
			&& nHorizOffset == Right.nHorizOffset
			&& nVertOffset == Right.nVertOffset
			&& ImageSourceType == Right.ImageSourceType
			&& bPartVert == Right.bPartVert
			&& cbPartAll == Right.cbPartAll
			&& cbPartSel == Right.cbPartSel
			&& mapSourceCustomScale == Right.mapSourceCustomScale
			&& cbAlpha == Right.cbAlpha
			&& dwMask == Right.dwMask
			&& rcCorner == Right.rcCorner
			&& bCornerHole == Right.bCornerHole;
	}
};

namespace std
{
	template<> struct hash<tagDuiImageSection>
	{
		uint32_t operator()(const tagDuiImageSection &ImageSection) const;
	};
}

inline uint32_t tagDuiImageSection::GetID() const
{
	return hash<tagDuiImageSection>()(*this);
}

//////////////////////////////////////////////////////////////////////////
struct tagDuiComboxItem
{
	tagDuiComboxItem(int nItem = 0, CMMString strDescribe = _T(""))
		: nItem(nItem)
		, strDescribe(strDescribe)
	{

	}

	int									nItem = 0;
	CMMString							strDescribe;
};

typedef vector<tagDuiComboxItem> VecDuiComboxItem;

struct tagDuiCombox
{
	VecDuiComboxItem					vecItem;
	uint32_t							uID = 0;

	uint32_t GetID();
};

namespace std
{
	template<> struct hash<tagDuiCombox>
	{
		inline uint32_t operator()(const tagDuiCombox &AttriCombox) const
		{
			CMMString strInfo;
			for (auto &Item : AttriCombox.vecItem)
			{
				strInfo += CMMStrHelp::Format(_T("%d"), Item.nItem);
				strInfo += Item.strDescribe;
			}

			return CMMHash::GetHash(strInfo);
		}
	};
}

inline uint32_t tagDuiCombox::GetID()
{
	if (0 == uID)
	{
		uID = hash<tagDuiCombox>()(*this);
	}

	return uID;
}

//////////////////////////////////////////////////////////////////////////
//horizstruct
struct tagHorizPosition
{
	enDuiHorizAlignType					HorizAlignType = HorizAlign_Left;
	int									nLeftAlignValue = 0;
	int									nRightAlignValue = 0;
	int									nFixedWidth = 0;
};

//vertstruct
struct tagVertPosition
{
	enDuiVertAlignType					VertAlignType = VertAlign_Top;
	int									nTopAlignValue = 0;
	int									nBottomAlignValue = 0;
	int									nFixedHeight = 0;
};

struct tagDuiPosition
{
	bool								bFloat = false;
	tagHorizPosition					HorizPosition = {};
	tagVertPosition						VertPosition = {};

	uint32_t GetID() const;
};

namespace std
{
	template<> struct hash<tagDuiPosition>
	{
		inline uint32_t operator()(const tagDuiPosition &Position) const
		{
			CMMString strInfo;
			strInfo += CMMStrHelp::Format(_T("%d"), Position.bFloat);
			strInfo += CMMStrHelp::Format(_T("-%d-%d-%d-%d"), Position.HorizPosition.HorizAlignType, Position.HorizPosition.nLeftAlignValue,
				Position.HorizPosition.nRightAlignValue, Position.HorizPosition.nFixedWidth);
			strInfo += CMMStrHelp::Format(_T("-%d-%d-%d-%d"), Position.VertPosition.VertAlignType, Position.VertPosition.nTopAlignValue,
				Position.VertPosition.nBottomAlignValue, Position.VertPosition.nFixedHeight);

			return CMMHash::GetHash(strInfo);
		}
	};
}

inline uint32_t tagDuiPosition::GetID() const
{
	return hash<tagDuiPosition>()(*this);
}

//////////////////////////////////////////////////////////////////////////
struct tagDuiListInfo
{
	CDUIAttributeTextStyle *			pAttributeItemTextStyleNormal = NULL;
	CDUIAttributeTextStyle *			pAttributeItemTextStyleHot = NULL;
	CDUIAttributeTextStyle *			pAttributeItemTextStyleSelNormal = NULL;
	CDUIAttributeTextStyle *			pAttributeItemTextStyleSelHot = NULL;
	CDUIAttributeTextStyle *			pAttributeItemTextStyleDisabled = NULL;

	//item status
	CDUIAttributeColorSwitch *			pAttributeItemStatusColorNormal = NULL;
	CDUIAttributeColorSwitch *			pAttributeItemStatusColorHot = NULL;
	CDUIAttributeColorSwitch *			pAttributeItemStatusColorSelNormal = NULL;
	CDUIAttributeColorSwitch *			pAttributeItemStatusColorSelHot = NULL;
	CDUIAttributeColorSwitch *			pAttributeItemStatusColorDisabled = NULL;

	CDUIAttriImageSection *				pAttributeItemStatusImageNormal = NULL;
	CDUIAttriImageSection *				pAttributeItemStatusImageHot = NULL;
	CDUIAttriImageSection *				pAttributeItemStatusImageSelNormal = NULL;
	CDUIAttriImageSection *				pAttributeItemStatusImageSelHot = NULL;
	CDUIAttriImageSection *				pAttributeItemStatusImageDisabled = NULL;

	CDUIAttributeColorSwitch *			pAttributeColorLine = NULL;
};

//////////////////////////////////////////////////////////////////////////
struct tagDuiRipple
{
	CDUISize							szBmpBuffer;
	std::vector<int8_t>					vecBufferRipple1;
	std::vector<int8_t>					vecBufferRipple2;
	bool								bHaveRipple = false;

	bool operator == (const tagDuiRipple &Right)
	{
		return Right.szBmpBuffer == szBmpBuffer
			&& Right.vecBufferRipple1 == vecBufferRipple1
			&& Right.vecBufferRipple2 == vecBufferRipple2;
	}
};

struct tagDuiRippleBitmap
{
	tagDuiRipple						Ripple;
	std::vector<Gdiplus::ARGB>			vecBmpSwap;
	std::vector<Gdiplus::ARGB>			vecBmpDest;
	HBITMAP								hBitmapSwap = NULL;
};

//////////////////////////////////////////////////////////////////////////
struct tagDuiXEditHistory
{
	bool								bAdd = false;
	enDuiRichTextItemType				ItemType = RichTextItem_Text;
	int									nCaretRowPre = -1;
	int									nCaretColumnPre = -1;
	int									nCaretRowNext = -1;
	int									nCaretColumnNext = -1;
	CMMString							strText;
	CMMString							strImageResName;
};

typedef std::vector<tagDuiXEditHistory> VecDuiXEditHistory;
typedef std::deque<tagDuiXEditHistory> QueDuiXEditHistory;

//////////////////////////////////////////////////////////////////////////
typedef struct tagDuiTimerInfo
{
	CDUIPropertyObject *				pPropObj = NULL;
	CDUIControlBase *					pControl = NULL;
	UINT								nLocalID = 0;
	HWND								hWnd = NULL;
	UINT								uWinTimer = 0;
	bool								bKilled = false;
} DuiTimerInfo;

typedef struct tagDuiTimerStore
{
	struct Item
	{
		std::function<void()>			pFunc = NULL;
		bool							bRepeat = false;
	};

	UINT								uNextID = 0x80000000;
	std::map<UINT_PTR, Item>			mapTimer;
} DuiTimerStore;

typedef struct tagDuiFindShortCut
{
	TCHAR								chChar = 0;
} DuiFindShortCut;

typedef std::vector<DuiTimerInfo> VecDuiTimerInfo;

//////////////////////////////////////////////////////////////////////////
struct tagDuiDropData
{
#ifndef DuiPlatform_SDL
	DWORD								dwKeyState = 0;
	DWORD								dwEffect = DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK;
	CMMDragDrop *						pDragDropFrom = NULL;
	IDataObject *						pIDataObject = nullptr;
	CDUIPoint							ptMouse;
	bool								bHasGUID = false;
	std::vector<CMMString>				vecDropFiles;
	std::vector<PCIDLIST_ABSOLUTE>		vecPIDL;
	std::vector<CMMString>				vecFileNameMap;
	bool								bAsyncMode = true;
	WPARAM								wParam = 0;
	LPARAM								lParam = 0;
#endif
};

//////////////////////////////////////////////////////////////////////////
struct tagDuiKLineChartItem
{
	SYSTEMTIME							tDate = {};
	float								fStart = 0.0f;
	float								fFinish = 0.0f;
	float								fHigh = 0.0f;
	float								fLow = 0.0f;
};

typedef std::vector<tagDuiKLineChartItem> VecDuiKLineChartItem;

//////////////////////////////////////////////////////////////////////////
typedef std::unordered_map<CDUIWnd*, tagDuiFile> MapWnd;

//////////////////////////////////////////////////////////////////////////
#pragma pack()
#endif
