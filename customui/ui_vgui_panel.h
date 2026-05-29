//========= Copyright Valve Corporation, All rights reserved. ============//
//
// VGUI host panel for CustomUI manager.
//
//=============================================================================//

#ifndef UI_VGUI_PANEL_H
#define UI_VGUI_PANEL_H
#ifdef _WIN32
#pragma once
#endif

#include <vgui_controls/Panel.h>
class CUICustomUIShell;

//-----------------------------------------------------------------------------
class CUIMenuVGuiPanel : public vgui::Panel
{
	DECLARE_CLASS_SIMPLE( CUIMenuVGuiPanel, vgui::Panel );

public:
	CUIMenuVGuiPanel( vgui::VPANEL parent, CUICustomUIShell *pShell );
	virtual ~CUIMenuVGuiPanel();

	CUICustomUIShell *GetShell() { return m_pShell; }

	virtual void Paint();
	virtual void OnThink();

	void EnsureOnTop();
	void ReleaseInputCapture();
	virtual void OnCursorMoved( int x, int y );
	virtual void OnMousePressed( vgui::MouseCode code );
	virtual void OnMouseReleased( vgui::MouseCode code );

private:
	CUICustomUIShell *m_pShell;
};

#endif // UI_VGUI_PANEL_H
