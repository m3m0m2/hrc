#if !defined CONFIG_HPP
#define CONFIG_HPP


#include <wx/config.h>
#include <wx/confbase.h>
#include <wx/fileconf.h>
#if defined WINDOW
#include <wx/msw/regconf.h>
#endif





class Config
{
  wxConfig* m_cfg;
//  bool m_hasconf;
  bool valid_id(wxString& s);
  bool m_reg;
public:
  Config();
//  bool has_conf();
  bool is_reg();
  bool has_conf();
  wxString get_id();
  void set_code(wxString& code);
  bool match();
  wxConfig* get_cfg();

private:
};

#endif

