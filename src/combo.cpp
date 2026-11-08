#include "combo.hpp"

BEGIN_EVENT_TABLE(Combo,wxComboBox)
END_EVENT_TABLE()


Combo::Combo(wxWindow* parent, wxWindowID id, const wxString& value, const wxPoint& pos, const wxSize& size, int n, const wxString choices[], long style, const wxValidator& validator, const wxString& name):
	wxComboBox(parent,id,value,pos,size,n,choices,style,validator,name)
{
  //inside constructor
  wxSize sz;
  int em_x,em_y;
  wxFont font=GetFont();
  GetTextExtent(_T("m"),&em_x,&em_y,NULL,NULL,&font);

#if defined OS_WINDOWS
  float k=7.5;
#else
  float k=4.7;
#endif
  int min_pt=20,max_pt=40;
  int pts=(int)(k*em_x);
  if(pts<min_pt)pts=min_pt;
  if(pts<max_pt)pts=max_pt;

  sz=GetMaxSize();
  sz.SetWidth(pts);
  SetMinSize(sz);
  sz.SetWidth(pts);
  SetSize(sz);
  sz.SetWidth(pts);
  SetMaxSize(sz);
}
