//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Lightweight Panorama-style UI element tree.
//
//=============================================================================//

#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H
#ifdef _WIN32
#pragma once
#endif

#include "utlvector.h"
#include "color.h"

class CUIStyleSheet;

//-----------------------------------------------------------------------------
enum EUIElementType
{
	UI_ELEMENT_ROOT = 0,
	UI_ELEMENT_PANEL,
	UI_ELEMENT_BUTTON,
	UI_ELEMENT_LABEL,
};

enum EUITextAlign
{
	UI_ALIGN_LEFT = 0,
	UI_ALIGN_CENTER,
	UI_ALIGN_RIGHT,
};

//-----------------------------------------------------------------------------
struct CUIStyleState
{
	float	m_flX;
	float	m_flY;
	float	m_flWidth;
	float	m_flHeight;
	bool	m_bXPercent;
	bool	m_bYPercent;
	bool	m_bWidthPercent;
	bool	m_bHeightPercent;
	bool	m_bHasPosition;
	bool	m_bHasSize;

	Color	m_bgColor;
	bool	m_bHasBgColor;
	float	m_flBorderRadius;
	bool	m_bHasBorderRadius;
	float	m_flOpacity;
	bool	m_bHasOpacity;

	int		m_iFontSize;
	bool	m_bHasFontSize;
	Color	m_textColor;
	bool	m_bHasTextColor;
	EUITextAlign m_TextAlign;
	bool	m_bHasTextAlign;

	bool	m_bDisplayNone;
	bool	m_bHasDisplay;

	CUIStyleState();

	void Merge( const CUIStyleState &other );
};

//-----------------------------------------------------------------------------
class CUIElement
{
public:
	CUIElement( EUIElementType type );
	~CUIElement();

	EUIElementType GetType() const { return m_Type; }

	void SetId( const char *pszId );
	const char *GetId() const { return m_szId; }

	void SetClasses( const char *pszClasses );
	bool HasClass( const char *pszClass ) const;

	void SetText( const char *pszText );
	const char *GetText() const { return m_szText; }

	void SetCommand( const char *pszCommand );
	const char *GetCommand() const { return m_szCommand; }

	void SetVisible( bool bVisible ) { m_bVisible = bVisible; }
	bool IsVisible() const { return m_bVisible; }

	void SetLayoutHidden( bool bHidden );
	bool IsLayoutHidden() const { return m_bLayoutHidden; }
	bool ShouldDraw() const { return m_bVisible && !m_bLayoutHidden; }

	void SetParent( CUIElement *pParent );
	CUIElement *GetParent() { return m_pParent; }
	const CUIElement *GetParent() const { return m_pParent; }

	int GetChildCount() const { return m_Children.Count(); }
	CUIElement *GetChild( int i ) { return m_Children[i]; }
	const CUIElement *GetChild( int i ) const { return m_Children[i]; }
	CUIElement *AddChild( CUIElement *pChild );

	CUIElement *FindById( const char *pszId );

	void ApplyStyles( const CUIStyleSheet &sheet, bool bHovered );
	void ComputeLayout( int parentX, int parentY, int parentW, int parentH );

	int GetAbsX() const { return m_iAbsX; }
	int GetAbsY() const { return m_iAbsY; }
	int GetWidth() const { return m_iAbsW; }
	int GetHeight() const { return m_iAbsH; }

	const CUIStyleState &GetStyle() const { return m_Style; }

	bool HitTest( int x, int y, CUIElement **ppHit ) const;

	void SetHovered( bool bHovered ) { m_bHovered = bHovered; }
	bool IsHovered() const { return m_bHovered; }

private:
	static float ResolveMetric( float value, bool bPercent, int parentMetric );

	EUIElementType	m_Type;
	char			m_szId[64];
	char			m_szClassList[256];
	char			m_szText[256];
	char			m_szCommand[256];
	bool			m_bVisible;
	bool			m_bLayoutHidden;
	bool			m_bLayoutHiddenByShell;
	bool			m_bHovered;

	CUIElement		*m_pParent;
	CUtlVector<CUIElement *> m_Children;

	CUIStyleState	m_Style;
	int				m_iAbsX;
	int				m_iAbsY;
	int				m_iAbsW;
	int				m_iAbsH;
};

#endif // UI_ELEMENT_H
