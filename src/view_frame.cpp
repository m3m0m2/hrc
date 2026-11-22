// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#include <wx/gbsizer.h>

#include "view_frame.hpp"

BEGIN_EVENT_TABLE(ViewFrame, wxPanel)
EVT_CHECKBOX(wxID_ANY, ViewFrame::show_axis)
EVT_MOTION(ViewFrame::mouseMoved)
EVT_LEFT_DOWN(ViewFrame::mouseDown)
EVT_LEFT_UP(ViewFrame::mouseReleased)
EVT_LEAVE_WINDOW(ViewFrame::mouseLeftWindow)
EVT_KEY_DOWN(ViewFrame::keyPressed)
EVT_KEY_UP(ViewFrame::keyReleased)
EVT_MOUSEWHEEL(ViewFrame::mouseWheelMoved)
EVT_BUTTON(-1, ViewFrame::reset_view)
EVT_CONTEXT_MENU(ViewFrame::OnContext)
EVT_MENU(-1, ViewFrame::OnMenu)
END_EVENT_TABLE()

void ViewFrame::OnIdle(wxIdleEvent&)
{
    Refresh();
}

void ViewFrame::OnMenu(wxCommandEvent& ev)
{
    int cmd;
    int id = ev.GetId();
    if (id == wxID_CLOSE)
    {
        wxCommandEvent event(EVT_VIEW_CLOSE);
        event.SetEventObject(this);
        GetEventHandler()->AddPendingEvent(event);
    }
    else if (id > ID_MOVEX - ID_DELTA && id < ID_MOVEX + ID_DELTA)
    {
        cmd = id - ID_MOVEX;
        wxCommandEvent event(EVT_VIEW_MOVEX);
        event.SetEventObject(this);
        event.SetInt(cmd);
        GetEventHandler()->AddPendingEvent(event);
    }
    else if (id > ID_MOVEY - ID_DELTA && id < ID_MOVEY + ID_DELTA)
    {
        cmd = id - ID_MOVEY;
        wxCommandEvent event(EVT_VIEW_MOVEY);
        event.SetEventObject(this);
        event.SetInt(cmd);
        GetEventHandler()->AddPendingEvent(event);
    }
}

void ViewFrame::OnContext(wxContextMenuEvent& e)
{
    int i;
    int nitems = 3;
    wxMenu* menu;

    menu = new wxMenu;
    menu->Append(wxID_CLOSE, _("Close"));
    wxMenu* movex = new wxMenu;
    wxMenu* movey = new wxMenu;
    for (i = -nitems; i <= nitems; i++)
    {
        if (i == 0)
            continue;
        wxString str;
        if (i > 0)
            str = _T("+");
        str += wxString::Format(_T("%d"), i);
        movex->Append(ID_MOVEX + i, str);
        movey->Append(ID_MOVEY + i, str);
    }
    menu->Append(ID_CMDMOVEX, _T("Move X"), movex);
    menu->Append(ID_CMDMOVEY, _T("Move Y"), movey);

    PopupMenu(menu);
}

void ViewFrame::mouseMoved(wxMouseEvent& event)
{
    wxPostEvent(m_view, event);
}

void ViewFrame::mouseDown(wxMouseEvent& event)
{
    wxPostEvent(m_view, event);
    m_view->SetFocus();
    m_view->SetFocusFromKbd();
}

void ViewFrame::mouseWheelMoved(wxMouseEvent& event) {}

void ViewFrame::mouseReleased(wxMouseEvent& event)
{
    wxPostEvent(m_view, event);
    m_view->SetFocus();
    m_view->SetFocusFromKbd();
}

void ViewFrame::rightClick(wxMouseEvent& event) {}

void ViewFrame::mouseLeftWindow(wxMouseEvent& event) {}

void ViewFrame::keyPressed(wxKeyEvent& event)
{
    int c = event.GetKeyCode();
    m_view->keyPressed(event);
}

void ViewFrame::keyReleased(wxKeyEvent& event) {}

void ViewFrame::reset_view(wxCommandEvent& event)
{
    if (event.GetId() == ID_RESET)
    {
        m_view->reset();
    }
    m_view->SetFocus();
}

void ViewFrame::show_axis(wxCommandEvent& ev)
{
    m_view->drawAxis(m_checkaxis->GetValue());
    if (m_cover != NULL)
        m_view->SetCover(m_cover->GetValue()); // WEIRD but fast
    m_view->SetFocus();
}

void ViewFrame::set_rot(Rotation* rot)
{
    m_view->set_rot(rot);
}

void ViewFrame::SetPixel(int pixel)
{
    m_view->SetPixel(pixel);
}

void ViewFrame::zoom(bool bigger)
{
    m_view->zoom(bigger);
    m_view->Layout();
    Layout();
    m_parent->Refresh();
}

ViewFrame::ViewFrame(wxWindow* parent, HRC& cube, int_vector& view) : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNO_FULL_REPAINT_ON_RESIZE | wxWANTS_CHARS | wxBORDER_RAISED)
{
    int i;
    m_n = cube.m_n;
    m_l = cube.m_l;
    SetBackgroundColour(*wxWHITE);
    m_viewdim = 0;

    m_sizer = new wxBoxSizer(wxVERTICAL);

    m_view = new View(this, cube, view);
    m_sizer->Add(m_view, 1, wxEXPAND | wxALL);
    m_viewdim = m_view->m_dim;
    // FIX: check  m_viewdim>1 and <5
    wxGrid* grid = new wxGrid(this, -1, wxPoint(0, 0));
    grid->CreateGrid(2, m_n);
    grid->SetColLabelSize(1);
    grid->SetRowLabelSize(1);
    grid->SetMargins(10, 0);
    grid->DisableDragGridSize();

    for (i = 0; i < m_n; i++)
    {
        wxString x_i = wxString::Format(_T("x%d"), i + 1);
        grid->SetCellValue(0, i, x_i);
        grid->SetReadOnly(0, i);
    }

    for (i = 0; i < m_n; i++)
    {
        wxString s_i;
        if (view[i] == 0)
            s_i = wxString::Format(_T("*"));
        else
            s_i = wxString::Format(_T("%d"), view[i]);
        grid->SetCellValue(1, i, s_i);
        grid->SetReadOnly(1, i);
    }

    grid->Fit();
    grid->SetToolTip(_T("Subspace Shown in This View"));

    wxGridBagSizer* vsizer = new wxGridBagSizer();

    m_checkaxis = new wxCheckBox(this, wxID_ANY, _T("axis"));
    wxButton* reset = new wxButton(this, ID_RESET, _T("reset"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT);
    reset->SetToolTip(_T("Reset The Position"));
    m_checkaxis->SetToolTip(_T("Show Axis"));

    vsizer->Add(grid, wxGBPosition(0, 0), wxGBSpan(2, 1), wxALIGN_CENTER_VERTICAL);
    vsizer->Add(m_checkaxis, wxGBPosition(0, 1));

    m_cover = NULL;
    if (m_viewdim == 4)
    {
        m_cover = new wxCheckBox(this, wxID_ANY, _T("cover"));
        m_cover->SetToolTip(_T("Show Cover"));
        vsizer->Add(m_cover, wxGBPosition(1, 1));
    }
    if (m_viewdim == 4)
        vsizer->Add(reset, wxGBPosition(0, 2), wxGBSpan(2, 1), wxALIGN_CENTER_VERTICAL);
    else
        vsizer->Add(reset, wxGBPosition(1, 1));
    m_sizer->Add(vsizer, 0, wxALIGN_CENTER);

    SetSizer(m_sizer);
    SetAutoLayout(true);
    Layout();
}

ViewFrame::~ViewFrame()
{
}

void ViewFrame::dump()
{
}
