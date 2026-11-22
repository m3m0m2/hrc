// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#ifndef VIEW_FRAME_HPP
#define VIEW_FRAME_HPP

#include <wx/event.h>
#include <wx/glcanvas.h>
#include <wx/grid.h>
#include <wx/wx.h>

#include "defs.hpp"
#include "hrc.hpp"
#include "view.hpp"

class ViewFrame : public wxPanel
{
    enum
    {
        ID_DELTA = 50,
        ID_RESET = wxID_HIGHEST + 1,
        ID_CMDMOVEX,
        ID_CMDMOVEY,
        ID_MOVEX = ID_CMDMOVEY + ID_DELTA,
        ID_MOVEY = ID_CMDMOVEY + (3 * ID_DELTA)
    };

    int m_n, m_l; // face (not assigned) coordinates
    int m_viewdim;

    View* m_view;
    wxBoxSizer* m_sizer;
    wxCheckBox* m_checkaxis;
    wxCheckBox* m_cover;

  public:
    void set_rot(Rotation* rot);
    ViewFrame(wxWindow* parent, HRC& cube, int_vector& view);
    ~ViewFrame();
    void dump();
    void show_axis(wxCommandEvent& ev);
    void reset_view(wxCommandEvent& ev);
    void zoom(bool bigger);
    void SetPixel(int pixel);

  private:
    void OnIdle(wxIdleEvent&);

    void mouseMoved(wxMouseEvent& event);
    void mouseDown(wxMouseEvent& event);
    void mouseWheelMoved(wxMouseEvent& event);
    void mouseReleased(wxMouseEvent& event);
    void rightClick(wxMouseEvent& event);
    void mouseLeftWindow(wxMouseEvent& event);
    void keyPressed(wxKeyEvent& event);
    void keyReleased(wxKeyEvent& event);

    void OnContext(wxContextMenuEvent& event);
    void OnMenu(wxCommandEvent& ev);

    DECLARE_EVENT_TABLE()
};

#endif
