// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#if !defined ROT_WIDGET_HPP
#define ROT_WIDGET_HPP

#include <wx/gbsizer.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/string.h>
#include <wx/wx.h>

#include "combo.hpp"
#include "defs.hpp"
#include "hrc.hpp"

class RotWidget : public wxPanel
{
    enum
    {
        ID_COMBO_FROM = 1,
        ID_COMBO_TO,
        ID_CUT,
        ID_ROT,
        ID_INV,
        ID_RESTART,
        ID_SHUFFLE
    };

    wxWindow* m_parent;
    Combo *m_combo_from, *m_combo_to;
    std::vector<Combo*> m_cut_combos, m_dir_combos;
    wxButton *m_btn_restart, *m_btn_shuffle, *m_btn_rot, *m_btn_inv; // so can disable()
  public:
    Rotation* m_rot;
    int m_n;
    int m_l;

    Rotation* get_rot();
    RotWidget(wxWindow* parent, int n, int l);
    void reset_combo();
    void click_combo(wxCommandEvent& ev);
    void rot_button(wxCommandEvent& ev);
    void dump();
    void shuffle_button(wxCommandEvent& ev);
    void restart_button(wxCommandEvent& ev);

    void disable();

  private:
    DECLARE_EVENT_TABLE()
};

#endif
