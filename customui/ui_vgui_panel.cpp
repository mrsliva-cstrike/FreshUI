//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_vgui_panel.h"
#include "ui_shell.h"
#include <vgui/ISurface.h>
#include <vgui/IVGui.h>
#include <vgui/IPanel.h>
#include <vgui_controls/Controls.h>
#include "ienginevgui.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

using namespace vgui;

//-----------------------------------------------------------------------------
CUIMenuVGuiPanel::CUIMenuVGuiPanel( vgui::VPANEL parent, CUICustomUIShell *pShell )
	: BaseClass( NULL, "CustomUIMenuPanel" )
	, m_pShell( pShell )
{
	SetParent( parent );
	SetPaintBackgroundEnabled( false );
	SetPaintBorderEnabled( false );
	SetPaintEnabled( false );
	SetPostChildPaintEnabled( false );
	SetMouseInputEnabled( true );
	SetKeyBoardInputEnabled( false );
	SetZPos( 99999 );

	MakePopup( false );

	ivgui()->AddTickSignal( GetVPanel(), 50 );
}

//-----------------------------------------------------------------------------
CUIMenuVGuiPanel::~CUIMenuVGuiPanel()
{
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::EnsureOnTop()
{
	if ( !IsVisible() )
		return;

	MoveToFront();
	ipanel()->SetTopmostPopup( GetVPanel(), true );
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::ReleaseInputCapture()
{
	ipanel()->SetTopmostPopup( GetVPanel(), false );
	SetMouseInputEnabled( false );
	SetKeyBoardInputEnabled( false );
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::OnThink()
{
	BaseClass::OnThink();

	if ( !m_pShell )
		return;

	int w, h;
	surface()->GetScreenSize( w, h );
	SetBounds( 0, 0, w, h );

	const bool bGameUI = enginevgui && enginevgui->IsGameUIVisible();
	const bool bConsoleOpen = engine && engine->Con_IsVisible();
	const bool bShellActive = bGameUI && m_pShell->GetActiveManager()->IsVisible();
	//const bool bBlockInput = bShellActive && m_pShell->ShouldBlockEngineInput();

	SetVisible( bShellActive );

	if ( bConsoleOpen )
	{
		ReleaseInputCapture();
	}
	else if ( bShellActive )
	{
		SetMouseInputEnabled( true );
		EnsureOnTop();
		m_pShell->Update( w, h );
	}
	else
	{
		ReleaseInputCapture();
	}
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::Paint()
{
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::OnCursorMoved( int x, int y )
{
	BaseClass::OnCursorMoved( x, y );

	if ( m_pShell && IsVisible() && m_pShell->ShouldBlockEngineInput() )
	{
		m_pShell->OnMouseMove( x, y );
	}
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::OnMousePressed( vgui::MouseCode code )
{
	BaseClass::OnMousePressed( code );

	if ( m_pShell && IsVisible() && m_pShell->ShouldBlockEngineInput() )
	{
		m_pShell->OnMousePressed( code );
	}
}

//-----------------------------------------------------------------------------
void CUIMenuVGuiPanel::OnMouseReleased( vgui::MouseCode code )
{
	BaseClass::OnMouseReleased( code );

	if ( m_pShell && IsVisible() && m_pShell->ShouldBlockEngineInput() )
	{
		m_pShell->OnMouseReleased( code );
	}
}
