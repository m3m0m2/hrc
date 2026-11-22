// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#include "combo.hpp"

BEGIN_EVENT_TABLE(Combo, wxComboBox)
END_EVENT_TABLE()

Combo::Combo(wxWindow* parent, wxWindowID id, const wxString& value, const wxPoint& pos, const wxSize& size, int n, const wxString choices[], long style, const wxValidator& validator, const wxString& name) : wxComboBox(parent, id, value, pos, size, n, choices, style, validator, name)
{
    // Set fixed size to avoid resizing while changing selection
    int widthM;
    GetTextExtent("M", &widthM, NULL);
    SetMinSize(wxSize(6 * widthM, -1));
}
