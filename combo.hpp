#if !defined COMBO_HPP
#define COMBO_HPP

#include <wx/combobox.h>

class Combo : public wxComboBox
{
public:
  

  Combo(wxWindow* parent, wxWindowID id, const wxString& value = "", const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, int n = 0, const wxString choices[] = NULL, long style = 0, const wxValidator& validator = wxDefaultValidator, const wxString& name = "comboBox");
//:wxComboBox(parent,id,value,pos,size,n,choices,style,validator,name){}
  //Combo(wxWindow* parent, wxWindowID id, const wxString& value = "", const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, int n = 0, const wxString choices[] = NULL, long style = 0, const wxValidator& validator = wxDefaultValidator, const wxString& name = "comboBox"):wxComboBox(parent,id,value,pos,size,n,choices,style,validator,name){}

  

  DECLARE_EVENT_TABLE()
};









#endif

