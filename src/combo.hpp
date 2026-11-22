// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#if !defined COMBO_HPP
#define COMBO_HPP

#include <wx/combobox.h>

class Combo : public wxComboBox
{
  public:
    // style = wxCB_READONLY disallows typing arbirary text
    Combo(wxWindow* parent, wxWindowID id, const wxString& value = "", const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, int n = 0, const wxString choices[] = NULL, long style = wxCB_READONLY, const wxValidator& validator = wxDefaultValidator, const wxString& name = "comboBox");

    DECLARE_EVENT_TABLE()
};

#endif
