#include "dialog.hpp"

BEGIN_EVENT_TABLE(DlgNewCube,wxDialog)
EVT_SPINCTRL(-1,DlgNewCube::update_val)
END_EVENT_TABLE()


void DlgNewCube::update_val(wxSpinEvent& ev)
{
//  int id=ev.GetId();
  m_n=m_spin_dim->GetValue();
  m_l=m_spin_edge->GetValue();
}

DlgNewCube::DlgNewCube(wxWindow* parent):
  wxDialog(parent,(wxWindowID)-1,_T("New Cube"),wxDefaultPosition)
{
//wxMessageBox(_T("test0"), _("Debug"), wxICON_EXCLAMATION);
//    std::cout<<"debug1\n\r";
//  wxBoxSizer* s1=new wxBoxSizer(wxHORIZONTAL);
  wxBoxSizer* s1=new wxBoxSizer(wxVERTICAL);
  m_spin_dim=new wxSpinCtrl(this,-1);
  m_spin_dim->SetValue(3);
  m_spin_dim->SetRange(3,10);
  m_spin_edge=new wxSpinCtrl(this,-1);
  m_spin_edge->SetValue(3);
  m_spin_edge->SetRange(2,50);
//wxMessageBox(_T("test0a"), _("Debug"), wxICON_EXCLAMATION);
//sizer->Add(new wxStaticText(scrol,wxID_ANY, lbl),wxGBPosition(i,0),wxGBSpan(1,1),wxALL|flag|wxTOP,10);
  wxGridSizer* sizer=new wxGridSizer(2);
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Dimension:")), wxSizerFlags().Center());
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Dimension:")), 0,wxTOP|wxLEFT|wxALIGN_RIGHT,10);
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Dimension:")), 0,(wxLEFT|wxTOP|wxRIGHT)|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL,10);
  sizer->Add(new wxStaticText(this,wxID_ANY,_("Dimension:")), 0,(wxLEFT|wxTOP|wxRIGHT)|wxALIGN_RIGHT|wxALIGN_TOP,10);
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Dimension:")), wxGBPosition(0,0),wxGBSpan(1,1),wxLEFT|wxTOP|wxRIGHT|wxALIGN_RIGHT,10);
  //sizer->Add(m_spin_dim, wxSizerFlags().Center());
  //sizer->Add(m_spin_dim,0, wxTOP|wxRIGHT|wxALIGN_LEFT,10);
  sizer->Add(m_spin_dim,0, (wxLEFT|wxTOP|wxBOTTOM)|wxALIGN_LEFT,10);
  //sizer->Add(m_spin_dim,wxGBPosition(0,1),wxGBSpan(1,1),wxLEFT|wxTOP|wxRIGHT|wxALIGN_RIGHT,10);
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Size:")), wxSizerFlags().Center());
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Size:")), 0,(wxLEFT|wxBOTTOM|wxRIGHT)|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL,10);
  sizer->Add(new wxStaticText(this,wxID_ANY,_("Size:")), 0,(wxLEFT|wxBOTTOM|wxRIGHT)|wxALIGN_RIGHT|wxALIGN_TOP,10);
  //sizer->Add(new wxStaticText(this,wxID_ANY,_("Size:")),wxGBPosition(1,0),wxGBSpan(1,1),wxLEFT|wxRIGHT|wxALIGN_RIGHT,10);
  //sizer->Add(m_spin_edge, wxSizerFlags().Center());
  sizer->Add(m_spin_edge,0, (wxLEFT|wxBOTTOM|wxRIGHT)|wxALIGN_LEFT,10);
//  sizer->Add(m_spin_edge,wxGBPosition(1,1),wxGBSpan(1,1),wxLEFT|wxRIGHT|wxALIGN_RIGHT,10);
//wxMessageBox(_T("test0b"), _("Debug"), wxICON_EXCLAMATION);

  //sizer->Add(new wxButton(this,wxID_CANCEL));
  sizer->Add(new wxButton(this,wxID_CANCEL),0,wxALL|wxALIGN_CENTER,10);
//  sizer->Add(new wxButton(this,wxID_CANCEL),wxGBPosition(2,0),wxGBSpan(1,1),wxLEFT|wxRIGHT|wxBOTTOM|wxALIGN_CENTER,10);
  //sizer->Add(new wxButton(this,wxID_OK));
//  sizer->Add(new wxButton(this,wxID_OK),0,wxALL|wxALIGN_CENTER,10);
  sizer->Add(new wxButton(this,wxID_OK),0,wxALL|wxALIGN_CENTER,10);
//  sizer->Add(new wxButton(this,wxID_OK),wxGBPosition(2,1),wxGBSpan(1,1),wxLEFT|wxRIGHT|wxBOTTOM|wxALIGN_CENTER,10);
//wxMessageBox(_T("test1"), _("Debug"), wxICON_EXCLAMATION);
  SetSizer(sizer);
  sizer->SetSizeHints(this);
  Layout();
  Fit();
//  Layout();
//wxMessageBox(_T("test5"), _("Debug"), wxICON_EXCLAMATION);

  m_n=m_spin_dim->GetValue();
  m_l=m_spin_edge->GetValue();
}



BEGIN_EVENT_TABLE(DlgNewView,wxDialog)
EVT_COMBOBOX(-1,DlgNewView::update_status)
END_EVENT_TABLE()


void DlgNewView::update_status(wxCommandEvent& ev)
{
  int d=dim();
  if(d>=2 && d<=4) m_btnok->Enable(true);
  else m_btnok->Enable(false);
}

DlgNewView::DlgNewView(wxWindow* parent,HRC& hrc):
	wxDialog(parent,-1,_("Create View"),wxDefaultPosition),m_n(hrc.m_n),m_l(hrc.m_l)
{
  int i;
  wxSize sz;
  int em_x,em_y;
  wxGridBagSizer* sizer = new wxGridBagSizer();

//  GetTextExtent(_T("m"),&em_x,&em_y);
  wxFont font=wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
  GetTextExtent(_T("m"),&em_x,&em_y,NULL,NULL,&font);

//  m_coord=new int_vector;

  for(i=0;i<m_n;i++)
  {
    wxString x_i=wxString::Format(_T("x%d"),i+1);
    wxStaticText* label=new wxStaticText(this,-1,x_i,wxDefaultPosition,wxDefaultSize);
    sizer->Add(label,wxGBPosition(0,i+1),wxGBSpan(1,1),wxALIGN_CENTER|wxALL,10);
  }
  wxStaticText* label_space=new wxStaticText(this,-1,_T("Select space:"));
  sizer->Add(label_space,wxGBPosition(1,0),wxGBSpan(1,1),wxLEFT|wxRIGHT|wxALIGN_CENTER_VERTICAL,10);
  //sizer->Add(label_space,wxGBPosition(1,0),wxGBSpan(1,1),wxALL|wxALIGN_TOP,5);
  for(i=0;i<m_n;i++)
  {
//    wxComboBox* combo= new wxComboBox(this,id_cut+i);
///    wxComboBox* combo= new wxComboBox(this,i);
    Combo* combo= new Combo(this,i);
//    wxComboBox* combo= new wxComboBox(this,i,_T(""),wxDefaultPosition,wxSize(-1,-1));
    combo->Append(_T("*"));
    combo->Append(wxString::Format(_T("%d"),-m_l));
    combo->Append(wxString::Format(_T("%d"),m_l));
    combo->SetSelection(0);

/*
    sz=combo->GetMaxSize();
    sz.SetWidth(4*em_x);
    combo->SetMinSize(sz);
    sz.SetWidth(8*em_x);
    combo->SetMaxSize(sz);
*/

    //sizer->Add(combo,wxGBPosition(1,i+1),wxGBSpan(1,1),wxALL,5);
    if(i<m_n-1)
      sizer->Add(combo,wxGBPosition(1,i+1),wxGBSpan(1,1));
    else
      sizer->Add(combo,wxGBPosition(1,i+1),wxGBSpan(1,1),wxRIGHT,10);
    m_coord.push_back(combo);
  }
  sizer->Add(new wxButton(this,wxID_CANCEL),wxGBPosition(2,0),wxGBSpan(1,1),wxALL,10);
  m_btnok=new wxButton(this,wxID_OK);
  sizer->Add(m_btnok,wxGBPosition(2,1),wxGBSpan(1,m_n),wxALIGN_RIGHT|wxALL,10);
//  sizer->Add(m_btnok,wxGBPosition(2,1),wxGBSpan(1,m_n),wxSizerFlags().Right());
//  sizer->Add(new wxButton(this,wxID_OK),wxGBPosition(2,m_n-1),wxGBSpan(1,1));
  SetSizer(sizer);
  Fit();
  wxCommandEvent c;
  update_status(c);
//  update_status(wxCommandEvent());
}

int_vector* DlgNewView::value()
{
  int i;
  int_vector* v=new int_vector;
  for(i=0;i<m_n;i++)
  {
    wxString cell=m_coord[i]->GetValue();
    if(!cell.Cmp(_T("*")))
      v->push_back(0);
    else if(!cell.Cmp(wxString::Format(_T("%d"),m_l)))
      v->push_back(m_l);
    else
      v->push_back(-m_l);
  }
  return v;
}

int DlgNewView::dim()
{
  int i,d=0;
  int_vector* v=value();
  for(i=0;i<m_n;i++)
    if((*v)[i]==0)d++;
  delete v;
  return d;
}

DlgInfo::DlgInfo(wxWindow* parent,HRC& hrc):
	wxDialog(parent,-1,_("Cube Info"),wxDefaultPosition),m_hrc(hrc)
{
  wxString str1,str2;
  wxGridBagSizer* sizer = new wxGridBagSizer();
  wxStaticText* lbl1,*lbl2;

  //label=new wxStaticText(this,-1,x_i,wxDefaultPosition,wxDefaultSize);
  str1=_("Dimension:");str2.Printf(_("%d"),hrc.m_n);
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(0,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT|wxTOP,10);
  sizer->Add(15,5);
  sizer->Add(lbl2,wxGBPosition(0,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT|wxTOP,10);

  str1=_("Size:");str2.Printf(_("%d"),hrc.m_l);
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(1,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(1,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("Vertexes:");str2.Printf(_("%d"),hrc.info_vertexes());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(2,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(2,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("2D boundaries:");str2.Printf(_("%d"),hrc.info_2Dboundaries());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(3,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(3,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("Facelets:");str2.Printf(_("%d"),hrc.info_facelets());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(4,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(4,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("Edges on vertex:");str2.Printf(_("%d"),hrc.info_edges_on_vertex());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(5,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(5,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("Faces on vertex:");str2.Printf(_("%d"),hrc.info_fac_on_vertex());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(6,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(6,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("Faces on edge:");str2.Printf(_("%d"),hrc.info_fac_on_edge());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(7,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(7,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  str1=_("3D regions:");str2.Printf(_("%d"),hrc.info_3Dregions());
  lbl1=new wxStaticText(this,-1,str1);
  lbl2=new wxStaticText(this,-1,str2);
  sizer->Add(lbl1,wxGBPosition(8,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  sizer->Add(lbl2,wxGBPosition(8,2),wxGBSpan(1,1),wxALIGN_RIGHT|wxRIGHT,10);

  wxButton* btnok=new wxButton(this,wxID_OK);
  sizer->Add(btnok,wxGBPosition(9,0),wxGBSpan(1,3),wxALIGN_CENTER|wxALL,10);

  SetSizer(sizer);
  Fit();
//  Layout();
}
BEGIN_EVENT_TABLE(DlgInfo,wxDialog)
END_EVENT_TABLE()

DlgColors::DlgColors(wxWindow* parent):
//	wxDialog(parent,-1,_("Color Map"),wxDefaultPosition,wxSize(200,300))
	wxDialog(parent,-1,_("Color Map"),wxDefaultPosition),m_parent(parent)
{
  //wxScrolledWindow* scrol=new wxScrolledWindow(this,-1,wxDefaultPosition,wxSize(100,200),wxVSCROLL);
  wxScrolledWindow* scrol=new wxScrolledWindow(this,-1,wxDefaultPosition,wxDefaultSize,wxVSCROLL);

///  scrol->EnableScrolling(false,true);
//  scrol->EnableScrolling(true,true);
//  SetSize(200,300);

  wxGridBagSizer* ssizer = new wxGridBagSizer();
  //sizer->Add(lbl1,wxGBPosition(8,0),wxGBSpan(1,1),wxALIGN_RIGHT|wxLEFT,10);
  wxBoxSizer* hsizer=new wxBoxSizer(wxHORIZONTAL);
  //wxBoxSizer* hsizer=new wxBoxSizer(wxVERTICAL);
  int i,n;
  int flag=wxALIGN_CENTER|wxLEFT|wxRIGHT;
//  n=5;
  n=global_colors.m_n;
  SetTitle(wxString::Format(_("Color Map %d"),n-1));
  for(i=0;i<n;i++)
  {
    wxString lbl;
//    wxBoxSizer* hsizer=new wxBoxSizer(wxHORIZONTAL);
    if(i==0)
    {
      lbl=_("Index");
     // hsizer->Add(new wxStaticText(this,wxID_ANY, lbl),0,wxALL,10);
      ssizer->Add(new wxStaticText(scrol,wxID_ANY, lbl),wxGBPosition(i,0),wxGBSpan(1,1),wxALL|flag|wxTOP,10);
      lbl=_("Color");
      ssizer->Add(new wxStaticText(scrol,wxID_ANY, lbl),wxGBPosition(i,1),wxGBSpan(1,1),wxALL|flag|wxTOP,10);
      //hsizer->Add(new wxStaticText(scrol,wxID_ANY, lbl),0,wxLEFT|wxRIGHT|wxTOP,10);
      //vsizer->Add(hsizer);
      continue;
    }
    if(i==n)flag|=wxBOTTOM;
    lbl=wxString::Format(_("%d"),i);
    //hsizer->Add(new wxStaticText(scrol,wxID_ANY, lbl),0,wxLEFT|wxRIGHT,10);
    ssizer->Add(new wxStaticText(scrol,wxID_ANY, lbl),wxGBPosition(i,0),wxGBSpan(1,1),flag,10);
    //wxColour color=*wxBLACK;
    wxColour color=global_colors.get(i);
    //wxBitmap b = CreateColorBitmap(*wxBLACK);
    wxBitmap b = CreateColorBitmap(color);
    wxBitmapButton* bitmap=new wxBitmapButton(scrol,ID_COLOR+i,b,wxDefaultPosition,wxSize(50,25));
    m_buttons.push_back(bitmap);
    if(i==n-1)flag|=wxBOTTOM;
    ssizer->Add(bitmap,wxGBPosition(i,1),wxGBSpan(1,1),flag,10);
//    ssizer->Add(bitmap,wxGBPosition(i,1),wxALIGN_RIGHT|wxLEFT|wxRIGHT|wxTOP,10);
    //hsizer->Add(bitmap,0,wxLEFT|wxRIGHT,10);
//    hsizer->SetItemMinSize((size_t)1,180,20);
    //vsizer->Add(hsizer);
  }
//  ssizer->Add(10,60);
  //scrol->SetSizer(vsizer);
  scrol->SetSizer(ssizer);
  wxBoxSizer* rsizer=new wxBoxSizer(wxVERTICAL);
  flag=wxALIGN_CENTER|wxLEFT|wxRIGHT;
  rsizer->Add(new wxButton(this,wxID_DEFAULT, _("Default")),0,wxTOP|flag,10);
  rsizer->Add(new wxButton(this,wxID_REVERT, _("ReLoad")),0,flag,10);
  rsizer->Add(new wxButton(this,wxID_SAVE, _("Save")),0,flag,10);
  //rsizer->Add(new wxButton(this,wxID_OK, _("Ok")),0,flag|wxBOTTOM,10);
  rsizer->Add(new wxButton(this,wxID_OK),0,flag|wxBOTTOM,10);

//  scrol->SetVirtualSizeHints(100,200);
//  scrol->Layout();
  //hsizer->Add(scrol,1,wxEXPAND|wxALIGN_CENTER);
  scrol->SetScrollbars(20,20,50,50);
//  scrol->Layout();
  int scrolx,scroly,maxy;
  //wxSize scrolsz=scrol->GetMinSize();
  wxSize scrolsz=ssizer->GetMinSize();
  scrolx=scrolsz.GetWidth();
  scroly=scrolsz.GetHeight();
//std::cout<<"min size=("<<scrolx<<","<<scroly<<")\n";
  maxy=(int)(2.2*scrolx);
  if(scroly>maxy)scroly=maxy;
//  scrol->SetVirtualSizeHints(scrolx,scroly);
  scrol->SetVirtualSize(scrolx,scroly);
//  scrol->Layout();

  hsizer->Add(scrol,1,wxEXPAND|wxALL|wxALIGN_CENTER);
//  hsizer->Add(20,10);
  hsizer->Add(10,10);
  hsizer->Add(rsizer,0,wxALL|wxALIGN_CENTER);
  SetSizer(hsizer);
//  Layout();
//  scrol->Layout();
//  scrol->GetVirtualSize(&scrolx,&scroly);
//  if(scroly>maxy) scrol->SetClientSize(scrolx,maxy);
///  FitInside();
//  scrol->SetSize(150,300);
//  Fit();
  wxSize rsizersz=rsizer->GetMinSize();
  int szx=scrolx+rsizersz.GetWidth()+40;
  int szy=scroly+rsizersz.GetHeight()+10;
//  scrol->SetVirtualSizeHints(scrolx,scroly);
//  scrol->SetVirtualSize(scrolx,scroly);
//  scrol->SetSize(scrolx,scroly);
//  SetSize(3*scrolx,scroly);
  SetSize(szx,szy);
  Layout();
//  Refresh();
//  global_colors.
}
void DlgColors::OnClick(wxCommandEvent& event)
{
//std::cout<<"choose a color\n";
  int id=event.GetId();
  if(id==wxID_SAVE) //save to config file
  {
    global_colors.save();
    return;
  }
  if(id==wxID_OK)	//save colors in config, storage and propagate new data on views
  {
    event.Skip();
    return;
  }
  if(id==wxID_DEFAULT)	//generate new map
    global_colors.load_default();
  if(id==wxID_REVERT) //save to config file
    global_colors.load();

  if(id==wxID_DEFAULT || id==wxID_REVERT)	//update interface accoring to global_colors
  {
    int i;
    for(i=1;i<global_colors.m_n;i++)
    {
      wxColour color=global_colors.get(i);
      wxBitmapButton* btn=m_buttons[i-1];
      btn->SetBitmapLabel(CreateColorBitmap(color));
    }
    Refresh();
    m_parent->Refresh();
    return;
  }
  if(id<ID_COLOR)
  {
    event.Skip();
    return;
  }
  id-=ID_COLOR;

  wxColourData cd;
  cd.SetColour(global_colors.get(id));
  wxColourDialog dlg(this,&cd);
  dlg.SetTitle(_("Color Picker"));
  if (dlg.ShowModal() != wxID_OK)
    return;
  wxColour color=dlg.GetColourData().GetColour();
  wxBitmapButton* btn=m_buttons[id-1];
  btn->SetBitmapLabel(CreateColorBitmap(color));
  global_colors.set(id,color);
  m_parent->Refresh();

  //event.GetId())
}


wxBitmap DlgColors::CreateColorBitmap(const wxColour& c)
{
  wxImage image;
  image.Create(25,14);
  for (int x = 0; x < 25; ++x)
    for (int y = 0; y < 14; ++y)
    {
      wxColour pixcol = c;
      if (x == 0 || x == 24 || y == 0 || y == 13)
      pixcol = *wxBLACK;
      image.SetRGB(x, y, pixcol.Red(), pixcol.Green(), pixcol.Blue());
    }
    return wxBitmap(image);
}


BEGIN_EVENT_TABLE(DlgColors,wxDialog)
//EVT_BUTTON(ID_BorderColor, SettingsPanel::OnSetColor)
EVT_BUTTON(-1, DlgColors::OnClick)
END_EVENT_TABLE()

#if 0
  lsizer->Add( sbox=new wxStaticBox(this,wxID_ANY,_T("Main Frame")),
              wxGBPosition(0,0),wxGBSpan(2,2),wxALL|flag,10);
  sbsizer=new wxStaticBoxSizer(sbox,wxVERTICAL);
  wxGridBagSizer* s1 = new wxGridBagSizer();

  s1->Add( new wxStaticText(this,wxID_ANY,_T("Width")),
              wxGBPosition(0,0),wxGBSpan(1,1),flag,10);
  s1->Add( m_frame_width=new wxSpinCtrl(this,-1,_T("width")),
              wxGBPosition(0,1),wxGBSpan(1,1),flag,10);
  s1->Add( new wxStaticText(this,wxID_ANY,_T("Height")),
              wxGBPosition(1,0),wxGBSpan(1,1),flag,10);
  s1->Add( m_frame_height=new wxSpinCtrl(this,-1,_T("height")),
              wxGBPosition(1,1),wxGBSpan(1,1),flag,10);
  sbsizer->Add(s1);

  lsizer->Add( new wxStaticBox(this,wxID_ANY,_T("Views")),
              wxGBPosition(3,0),wxGBSpan(2,2),wxALL|flag,10);
  lsizer->Add( new wxStaticText(this,wxID_ANY,_T("Cells for row")),
              wxGBPosition(4,0),wxGBSpan(1,1),flag,10);
  lsizer->Add( m_view_cols=new wxSpinCtrl(this,-1,_T("cells on row")),
              wxGBPosition(4,1),wxGBSpan(1,1),flag,10);

  lsizer->Add( new wxStaticBox(this,wxID_ANY,_T("Rotations")),
              wxGBPosition(5,0),wxGBSpan(3,2),wxALL|flag,10);
  lsizer->Add( new wxStaticText(this,wxID_ANY,_T("Number shuffles")),
              wxGBPosition(6,0),wxGBSpan(1,1),flag,10);
  lsizer->Add( m_nshuf=new wxSpinCtrl(this,-1,_T("random shuffles")),
              wxGBPosition(6,1),wxGBSpan(1,1),flag,10);
  lsizer->Add( new wxStaticText(this,wxID_ANY,_T("Shuffle time [ms]")),
              wxGBPosition(7,0),wxGBSpan(1,1),flag,10);
  lsizer->Add( m_time_shuf=new wxSpinCtrl(this,-1,_T("shuffle time")),
              wxGBPosition(7,1),wxGBSpan(1,1),flag,10);
  lsizer->Add( new wxStaticText(this,wxID_ANY,_T("Rotation time [ms]")),
              wxGBPosition(8,0),wxGBSpan(1,1),flag,10);
  lsizer->Add( m_time_rot=new wxSpinCtrl(this,-1,_T("rotation time")),
              wxGBPosition(8,1),wxGBSpan(1,1),wxBOTTOM|flag,10);

#endif

//DlgSettings::DlgSettings(wxWindow* parent):
DlgSettings::DlgSettings(MainFrame* parent):
	wxDialog((wxWindow*)parent,-1,_("Settings"),wxDefaultPosition),m_parent(parent)
{
//  wxSizer* sizerLeft=new wxBoxSizer(wxVERTICAL
  int flag=wxCENTER|wxRIGHT|wxLEFT|wxEXPAND;
  wxGridBagSizer* lsizer = new wxGridBagSizer();
  m_loading=true;
  //wxStaticBox* sb1=new wxStaticBox(this,wxID_ANY,_T("Main Frame"));

  //wxSpinCtrl* sp_winwidth=
//new wxSpinCtrl(this,-1,_T("edge"));
  //m_spin_edge->SetRange(2,50);
  //lsizer->Add(sb1  ,wxGBPosition(0,0),wxGBSpan(1,1),wxALL|flag,10);
  //wxSpinCtrl* m_frame_width,* m_frame_height,* m_view_cols,* m_nshuf,* m_time_shuf,* m_time_rot;
  wxStaticBox* sbox;
  wxStaticBoxSizer* sbsizer;

//  lsizer->Add(

//              wxGBPosition(0,0),wxGBSpan(2,2),wxALL|flag,10);
  sbox=new wxStaticBox(this,wxID_ANY,_T("Main Frame"));
  sbsizer=new wxStaticBoxSizer(sbox,wxVERTICAL);
  wxGridBagSizer* s1 = new wxGridBagSizer();

  s1->Add( new wxStaticText(this,wxID_ANY,_T("Width")),
              wxGBPosition(0,0),wxGBSpan(1,1),flag,10);
  s1->Add( m_frame_width=new wxSpinCtrl(this,-1,_T("width")),
              wxGBPosition(0,1),wxGBSpan(1,1),flag,10);
  s1->Add( new wxStaticText(this,wxID_ANY,_T("Height")),
              wxGBPosition(1,0),wxGBSpan(1,1),flag,10);
  s1->Add( m_frame_height=new wxSpinCtrl(this,-1,_T("height")),
              wxGBPosition(1,1),wxGBSpan(1,1),flag,10);
  sbsizer->Add(s1);
  lsizer->Add(sbsizer,wxGBPosition(0,0),wxGBSpan(1,1),wxALL|flag,10);

  sbox=new wxStaticBox(this,wxID_ANY,_T("Views"));
  sbsizer=new wxStaticBoxSizer(sbox,wxVERTICAL);
  wxGridBagSizer* s2 = new wxGridBagSizer();

  s2->Add( new wxStaticText(this,wxID_ANY,_T("Cells for row")),
              wxGBPosition(0,0),wxGBSpan(1,1),flag,10);
  s2->Add( m_view_cols=new wxSpinCtrl(this,-1,_T("cells on row")),
              wxGBPosition(0,1),wxGBSpan(1,1),flag,10);
  sbsizer->Add(s2);
  lsizer->Add(sbsizer,wxGBPosition(1,0),wxGBSpan(1,1),wxALL|flag,10);

  sbox= new wxStaticBox(this,wxID_ANY,_T("Rotations"));
  sbsizer=new wxStaticBoxSizer(sbox,wxVERTICAL);
  wxGridBagSizer* s3 = new wxGridBagSizer();

  s3->Add( new wxStaticText(this,wxID_ANY,_T("Number shuffles")),
              wxGBPosition(0,0),wxGBSpan(1,1),flag,10);
  s3->Add( m_nshuf=new wxSpinCtrl(this,-1,_T("random shuffles")),
              wxGBPosition(0,1),wxGBSpan(1,1),flag,10);
  s3->Add( new wxStaticText(this,wxID_ANY,_T("Shuffle time [ms]")),
              wxGBPosition(1,0),wxGBSpan(1,1),flag,10);
  s3->Add( m_time_shuf=new wxSpinCtrl(this,-1,_T("shuffle time")),
              wxGBPosition(1,1),wxGBSpan(1,1),flag,10);
  s3->Add( new wxStaticText(this,wxID_ANY,_T("Rotation time [ms]")),
              wxGBPosition(2,0),wxGBSpan(1,1),flag,10);
  s3->Add( m_time_rot=new wxSpinCtrl(this,-1,_T("rotation time")),
              wxGBPosition(2,1),wxGBSpan(1,1),wxBOTTOM|flag,10);
  sbsizer->Add(s3);
  lsizer->Add(sbsizer,wxGBPosition(2,0),wxGBSpan(1,1),wxALL|flag,10);


//  lsizer->Add(10,10,wxGBPosition(5,0),wxGBSpan(1,1),flag,10);
  flag=wxCENTER|wxRIGHT|wxLEFT;
  wxBoxSizer* rsizer=new wxBoxSizer(wxVERTICAL);
  rsizer->Add(new wxButton(this,wxID_DEFAULT, _("Default")),0,flag|wxTOP,10);
  rsizer->Add(new wxButton(this,wxID_REVERT, _("ReLoad")),0,flag,10);
  rsizer->Add(new wxButton(this,wxID_SAVE, _("Save")),0,flag,10);
  rsizer->Add(new wxButton(this,wxID_OK),0,flag|wxBOTTOM,10);
  lsizer->Add(rsizer,wxGBPosition(0,1),wxGBSpan(3,1),wxALIGN_CENTER_VERTICAL|wxALL|flag,10);

  SetSizer(lsizer);

  lsizer->Fit(this);
  lsizer->SetSizeHints(this);
///    sizerTop->Fit(this);
//    sizerTop->SetSizeHints(this);
  //get_current();
  m_frame_width->SetRange(400,1800);
  m_frame_height->SetRange(500,1600);
  m_view_cols->SetRange(1,10);
  m_nshuf->SetRange(1,50);
  m_time_shuf->SetRange(20,4000);
  m_time_rot->SetRange(20,4000);
  get_current();

}

/*
void DlgSettings::OnButton(wxCommandEvent& ev)
{

}
*/
void DlgSettings::OnSpin(wxSpinEvent& ev)
{
//std::cout<<"on spin id="<<ev.GetId()<<"\n";
  set_current();
}
void DlgSettings::OnDefault(wxCommandEvent& event)
{
  m_parent->default_settings();
  get_current();
}
void DlgSettings::OnSave(wxCommandEvent& event)
{
  //wxSpinCtrl* m_frame_width,* m_frame_height,* m_view_cols,* m_nshuf,* m_time_shuf,* m_time_rot;
//std::cout<<"saving settings\n";
  m_parent->save_settings();
}
void DlgSettings::OnReload(wxCommandEvent& event)
{
  m_parent->load_settings();
  get_current();
}
void DlgSettings::OnOk(wxCommandEvent& event)
{
}

void DlgSettings::get_current()
{
  //wxSpinCtrl* m_frame_width,* m_frame_height,* m_view_cols,* m_nshuf,* m_time_shuf,* m_time_rot;
  int value;
  m_loading=true;
  wxSize sz=m_parent->GetSize();

  m_frame_width->SetValue(sz.x);
  m_frame_height->SetValue(sz.y);

  value=m_parent->get_view_cols();
  m_view_cols->SetValue(value);

  value=m_parent->get_nshuf();
  m_nshuf->SetValue(value);

  value=m_parent->get_time_shuf();
  m_time_shuf->SetValue(value);

  value=m_parent->get_time_rot();
  m_time_rot->SetValue(value);
  m_loading=false;
}
void DlgSettings::set_current()
{
  if(m_loading)return;
  int value;
  wxSize sz;
  sz.x=m_frame_width->GetValue();
  sz.y=m_frame_height->GetValue();
  m_parent->SetSize(sz);

  value=m_view_cols->GetValue();
  m_parent->set_view_cols(value);

  value=m_nshuf->GetValue();
  m_parent->set_nshuf(value);

  value=m_time_shuf->GetValue();
  m_parent->set_time_shuf(value);

  value=m_time_rot->GetValue();
  m_parent->set_time_rot(value);
}


BEGIN_EVENT_TABLE(DlgSettings,wxDialog)
//EVT_BUTTON(-1, DlgColors::OnClick)
EVT_SPINCTRL(-1,DlgSettings::OnSpin)
EVT_BUTTON(wxID_DEFAULT, DlgSettings::OnDefault)
EVT_BUTTON(wxID_REVERT, DlgSettings::OnReload)
EVT_BUTTON(wxID_SAVE, DlgSettings::OnSave)
//EVT_BUTTON(wxID_OK, DlgColors::OnOk)
END_EVENT_TABLE()





//               _("(c) Copyright 2009, Mauro Meneghin mm@g1ld0.it");
// wxMessageBox(str, _("About HRC"), wxOK, this);
DlgAbout::DlgAbout(wxWindow* parent):wxDialog((wxWindow*)parent,-1,_("Settings"),wxDefaultPosition)
{
    wxString str=_("Hyper Rubik Cube ")+hrc_version+_("\nA game of Rubik Cube with 3 or more dimensions.\n")+
               _("Developer: Mauro Meneghin mm@g1ld0.it\n");
    wxSizer* sizer=new wxBoxSizer(wxVERTICAL);
    int flag=wxRIGHT|wxLEFT|wxCENTER;
    sizer->Add( new wxStaticText(this,wxID_ANY,str),0,flag|wxTOP,10);
    str=_("http://g1ld0.is-a-geek.net/hrc");
    sizer->Add( new wxHyperlinkCtrl(this,wxID_ANY,str,str),0,flag,10);
    sizer->Add(new wxButton(this,wxID_OK),0,flag|wxTOP|wxBOTTOM,10);
    SetSizer(sizer);
    sizer->Fit(this);
    sizer->SetSizeHints(this);
}
BEGIN_EVENT_TABLE(DlgAbout,wxDialog)
END_EVENT_TABLE()


