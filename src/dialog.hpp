// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#if !defined DIALOG_HPP
#define DIALOG_HPP

#include <vector>

#include <wx/combobox.h>
#include <wx/dialog.h>
#include <wx/spinctrl.h>
#include <wx/wx.h>

#include <wx/gbsizer.h>
#include <wx/sizer.h>
#include <wx/string.h>

#include "combo.hpp"
#include "defs.hpp"
#include "hrc.hpp"

class DlgNewCube : public wxDialog
{
    wxSpinCtrl* m_spin_dim;
    wxSpinCtrl* m_spin_edge;

    void update_val(wxSpinEvent& ev);

  public:
    int m_n;
    int m_l;

    DlgNewCube(wxWindow* parent);

  private:
    DECLARE_EVENT_TABLE()
};

class DlgNewView : public wxDialog
{
    std::vector<Combo*> m_coord;

    wxButton* m_btnok;
    int m_n;
    int m_l;

  public:
    DlgNewView(wxWindow* parent, HRC& hrc);
    int_vector* value();
    int dim();
    void update_status(wxCommandEvent& ev);

  private:
    DECLARE_EVENT_TABLE()
};

class DlgInfo : public wxDialog
{
    HRC& m_hrc;

  public:
    DlgInfo(wxWindow* parent, HRC& hrc);

  private:
    DECLARE_EVENT_TABLE()
};

#include <wx/bmpbuttn.h>
#include <wx/colordlg.h>
#include <wx/gbsizer.h>

class DlgColors : public wxDialog
{
    enum
    {
        ID_COLOR = wxID_HIGHEST + 1
    };
    wxWindow* m_parent;

  public:
    DlgColors(wxWindow* parent);

  private:
    wxBitmap CreateColorBitmap(const wxColour& c);
    void OnClick(wxCommandEvent& event);

    std::vector<wxBitmapButton*> m_buttons;

    DECLARE_EVENT_TABLE()
};

class MainFrame;
#include "main_widget.hpp"

class DlgSettings : public wxDialog
{
    MainFrame* m_parent;
    wxSpinCtrl *m_frame_width, *m_frame_height, *m_view_cols, *m_nshuf, *m_time_shuf, *m_time_rot;
    bool m_loading;

  public:
    enum
    {
        ID_FRAME_WIDTH = 1,
        ID_FRAME_HEIGHT,
        ID_VIEW_COLS,
        ID_NSHUF,
        ID_TIME_SHUF,
        ID_TIME_ROT
    };
    DlgSettings(MainFrame* parent);
    void OnSpin(wxSpinEvent& event);

    void OnDefault(wxCommandEvent& event);
    void OnSave(wxCommandEvent& event);
    void OnReload(wxCommandEvent& event);
    void OnOk(wxCommandEvent& event);

    void get_current(); // get current status from MainFrame
    void set_current(); //

  private:
    DECLARE_EVENT_TABLE()
};

#include <wx/hyperlink.h>

class DlgAbout : public wxDialog
{
  public:
    DlgAbout(wxWindow* parent);

  private:
    DECLARE_EVENT_TABLE()
};

#endif
