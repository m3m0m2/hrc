// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#if !defined CONFIG_HPP
#define CONFIG_HPP

#include <wx/confbase.h>
#include <wx/config.h>
#include <wx/fileconf.h>
#if defined WINDOW
#include <wx/msw/regconf.h>
#endif

class Config
{
    wxConfig* m_cfg;
    bool m_reg;

  public:
    Config();
    bool is_reg();
    bool has_conf();
    void set_code(wxString& code);
    wxConfig* get_cfg();
};

#endif
