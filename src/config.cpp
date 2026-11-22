// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#include "config.hpp"

#include <wx/wx.h>
// for FileDialog
#include <wx/filedlg.h>
#include <wx/filename.h>

Config::Config()
{
    m_reg = false;
    m_cfg = new wxConfig(_("hrc_cfg"));
    wxString val("free_version");
    set_code(val);
    m_reg = true;
    //  wxMessageBox(_T("Error: Invalid license. You must buy a valid license\n")
    //               _T("at http://g1ld0.is-a-geek.net/hrc\n") ,_T("Fatal Error"),
    //                 wxICON_ERROR|wxOK);
}

void Config::set_code(wxString& code)
{
    m_reg = true;
    m_cfg->Write(_("/App/key"), code);
    m_cfg->Flush();
}

bool Config::has_conf()
{
    wxString key;
    return (m_cfg->Read(_("/App/key"), &key));
}

bool Config::is_reg()
{
    return m_reg;
}

wxConfig* Config::get_cfg()
{
    return m_cfg;
}
