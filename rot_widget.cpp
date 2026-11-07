#include "rot_widget.hpp"




Rotation* RotWidget::get_rot()
{
  return m_rot;
}

RotWidget::RotWidget(wxWindow* parent,int n,int l):
		m_n(n),m_l(l),wxPanel(parent)
{
  int i,j;
//  int em_x,em_y;
//  wxSize sz;

  int_vector* cut=new int_vector;
  cut->reserve(m_n);
  int_vector* dir=new int_vector;
  dir->reserve(m_n);
  for(i=0;i<m_n;i++)
  {
    cut->push_back(0);
    dir->push_back(0);
  }
  m_rot=new Rotation(0,0,*cut,*dir);
//  m_rot->m_angle=90.0;
  m_rot->m_angle=0.0;

  m_parent=parent;

//  GetTextExtent(_T("m"),&em_x,&em_y);

  wxGridBagSizer* sizer = new wxGridBagSizer();
//std::cout<<"ctor1\n";

  wxStaticText* label_rot=new wxStaticText(this,-1,_T("Rotate "));
  sizer->Add(label_rot,wxGBPosition(0,0),wxGBSpan(1,1));

  wxStaticText* label_from=new wxStaticText(this,-1,_T("from:"));
  sizer->Add(label_from,wxGBPosition(0,1),wxGBSpan(1,1),wxALIGN_RIGHT);
  m_combo_from= new Combo(this,ID_COMBO_FROM);
  for(i=0;i<m_n;i++)
  {
    m_combo_from->Append(wxString::Format(_T("x%d"),i+1));
  }
  m_combo_from->SetSelection(0);
/*
  sz=m_combo_from->GetMaxSize();
  sz.SetWidth(4*em_x);
  m_combo_from->SetMinSize(sz);
  sz.SetWidth(8*em_x);
  m_combo_from->SetMaxSize(sz);
*/
  sizer->Add(m_combo_from,wxGBPosition(0,2),wxGBSpan(1,1));

  wxStaticText* label_to=new wxStaticText(this,-1,_T("to:"));
  sizer->Add(label_to,wxGBPosition(0,3),wxGBSpan(1,1),wxALIGN_RIGHT);
  m_combo_to= new Combo(this,ID_COMBO_TO);
  for(i=1;i<m_n;i++)
  {
    m_combo_to->Append(wxString::Format(_T("x%d"),i+1));
  }
  m_combo_to->SetSelection(0);
/*
  sz=m_combo_to->GetMaxSize();
  sz.SetWidth(4*em_x);
  m_combo_to->SetMinSize(sz);
  sz.SetWidth(8*em_x);
  m_combo_to->SetMaxSize(sz);
*/
  sizer->Add(m_combo_to,wxGBPosition(0,4),wxGBSpan(1,1));

  for(i=0;i<m_n;i++)
  {
    wxString x_i=wxString::Format(_T("x%d"),i+1);
    wxStaticText* label=new wxStaticText(this,-1,x_i,wxDefaultPosition,wxDefaultSize);
    sizer->Add(label,wxGBPosition(1,i+1),wxGBSpan(1,1),wxALIGN_CENTER);
  }
  wxStaticText* label_cut=new wxStaticText(this,-1,_T("cut:"));
  label_cut->SetToolTip(_T("Cut the subspace to rotate here"));
  sizer->Add(label_cut,wxGBPosition(2,0),wxGBSpan(1,1));
  for(i=0;i<m_n;i++)
  {
    Combo* combo= new Combo(this,ID_CUT+i);
    for(j=0;j<=m_l;j++)
    {
      combo->Append(wxString::Format(_T("%d"),-m_l+j*2));
    }
    combo->SetSelection(0);
/*
    sz=combo->GetMaxSize();
    sz.SetWidth(4*em_x);
    combo->SetMinSize(sz);
    sz.SetWidth(8*em_x);
    combo->SetMaxSize(sz);
*/
//    m_combos.push_back(combo);
    sizer->Add(combo,wxGBPosition(2,i+1),wxGBSpan(1,1));
    m_cut_combos.push_back(combo);
  }
  wxStaticText* label_wise=new wxStaticText(this,-1,_T("wise:"));
  label_wise->SetToolTip(_T("Direction of the subspace to rotate respect to the cut (+ is after the cut, - is before)"));
  sizer->Add(label_wise,wxGBPosition(3,0),wxGBSpan(1,1));
  for(i=0;i<m_n;i++)
  {
    Combo* combo= new Combo(this,-1);
    combo->Append(_T("+"));
    combo->Append(_T("-"));
    combo->SetSelection(0);
/*
    sz=combo->GetMaxSize();
    sz.SetWidth(4*em_x);
    combo->SetMinSize(sz);
    sz.SetWidth(8*em_x);
    combo->SetMaxSize(sz);
*/
//    m_combos.push_back(combo);
    sizer->Add(combo,wxGBPosition(3,i+1),wxGBSpan(1,1));
    m_dir_combos.push_back(combo);
  }
  reset_combo();

//  wxButton* rot
  m_btn_rot=new wxButton(this,ID_ROT,_T("rot"));
//  wxButton* rot_inv
  m_btn_inv=new wxButton(this,ID_INV,_T("inv"));
  m_btn_rot->SetToolTip(_T("Direct Rotation (from->to)"));
  m_btn_inv->SetToolTip(_T("Inverse Rotation (to->from)"));
  sizer->Add(m_btn_inv,wxGBPosition(2,m_n+2),wxGBSpan(1,1));
  sizer->Add(m_btn_rot,wxGBPosition(3,m_n+2),wxGBSpan(1,1));

//new
  

  wxBoxSizer *brsizer = new wxBoxSizer( wxVERTICAL);
//  wxButton* restart
  m_btn_restart=new wxButton(this,ID_RESTART,_T("restart"));
//  wxButton* shuffle
  m_btn_shuffle=new wxButton(this,ID_SHUFFLE,_T("shuffle"));
  m_btn_restart->SetToolTip(_T("Restart from Solved Cube"));
  m_btn_shuffle->SetToolTip(_T("Random Shuffle"));

  brsizer->Add(m_btn_restart);
  brsizer->Add(m_btn_shuffle);

  wxBoxSizer *barsizer = new wxBoxSizer( wxHORIZONTAL );
  barsizer->Add(sizer,0,wxLEFT|wxBOTTOM|wxALIGN_LEFT,15);
  //barsizer->Add(sizer,0,wxBOTTOM|wxLEFT|wxALIGN_LEFT,15);
  barsizer->Add(10,10,1,wxEXPAND);
  //barsizer->Add(10,10,1);//,wxEXPAND);
  //barsizer->Add(brsizer,0,wxBOTTOM|wxRIGHT|wxALIGN_RIGHT|wxALIGN_BOTTOM,15);
  barsizer->Add(brsizer,0,wxRIGHT|wxBOTTOM|wxALIGN_RIGHT|wxALIGN_BOTTOM,15);

//  SetMargins(10,10);
//  SetSizer(sizer);
  SetSizer(barsizer);
  barsizer->SetSizeHints(this);
//  sizer->RecalcSizes();
  Layout();
//  Fit();

}

void RotWidget::disable()
{
  m_btn_restart->Enable(false);
  m_btn_shuffle->Enable(false);
  m_btn_rot->Enable(false);
  m_btn_inv->Enable(false);
}


/* set cut and wise combos, based on combo_from and combo_to */
void RotWidget::reset_combo()
{
  Combo* combo;
  int i,j;
  int x_from=m_combo_from->GetSelection();
  int x_to=m_combo_to->GetSelection();
//  std::cout<<"reset: from="<<x_from<<" to="<<x_to<<"\n";
  if(x_to>=x_from)x_to++;
  for(i=0;i<m_n;i++)
  {
    combo=m_cut_combos[i];
    if((i==x_from || i==x_to) && combo->GetCount()!=1) //readonly 1 value
    {
      combo->Clear();
      combo->Append(_T("*"));
      combo->SetSelection(0);
    }else if((i!=x_from && i!=x_to) && combo->GetCount()!=(m_l+1))
    {
      combo->Clear();
      for(j=0;j<=m_l;j++)
      {
        combo->Append(wxString::Format(_T("%d"),-m_l+j*2));
      }
      combo->SetSelection(0);
    }
    combo=m_dir_combos[i];
    if((i==x_from || i==x_to) && combo->GetCount()!=1) //readonly 1 value
    {
      combo->Clear();
      combo->Append(_T("*"));
      combo->SetSelection(0);
    }else if((i!=x_from && i!=x_to) && combo->GetCount()!=2)
    {
      combo->Clear();
      combo->Append(_T("+"));
      combo->Append(_T("-"));
      combo->SetSelection(0);
    }
  }

//set readonly
//  combo->SetWindowStyle(wxCB_READONLY);
}
void RotWidget::rot_button(wxCommandEvent& ev)
{
  int i;
  //TODO check angle>=89.9 before a new rotation
///  if(m_rot->m_angle<89.9)return;
  if(m_rot->m_angle>0.0)return;
  m_rot->m_angle=0.0;
//std::cout<<"id="<<ev.GetId()<<" rotate\n";
//create rotation object
  m_rot->m_xfrom=m_combo_from->GetSelection();
  m_rot->m_xto=m_combo_to->GetSelection();
  if(m_rot->m_xfrom<=m_rot->m_xto)
    m_rot->m_xto++;
  if(ev.GetId()==ID_INV) //swap
  {
    int tmp=m_rot->m_xfrom;
    m_rot->m_xfrom=m_rot->m_xto;
    m_rot->m_xto=tmp;
  }
  for(i=0;i<m_n;i++)
  {
    long val=0;
//    (m_rot->m_cut)[i]=(m_cut_combos[i]->GetValue()).
    (m_cut_combos[i]->GetValue()).ToLong(&val);
//    (m_rot->m_cut)[i]=val;
    (m_rot->m_cut)[i]=val;
    val=0;
    val=m_dir_combos[i]->GetSelection();
    (m_rot->m_dir)[i]=1-val;
//    (m_rot->m_dir)[i]=val;
  }
//  m_rot->dump();

  //wxCommandEvent e(wxEVT_CUBE_ROTATION,GetId());
  wxCommandEvent e(EVT_CUBE_ROTATION,GetId());
  e.SetEventObject(this);
  e.SetClientData(m_rot);
  m_parent->GetEventHandler()->ProcessEvent(e);
//  GetEventHandler()->ProcessEvent(e);

}
void RotWidget::click_combo(wxCommandEvent& ev)
{
//  std::cout<<"click combo from\n";
//  std::cout<<"id="<<ev.GetId()<<" string="<<ev.GetString().ToAscii()<<"\n";
  int id=ev.GetId();
  int i;
  if(id==ID_COMBO_FROM)
  {
//  m_combo_from->SetWindowStyle(wxCB_READONLY);
    int sel_from=m_combo_from->GetSelection();
    int sel_to=0;
    bool has_sel=false;
//    int sel_to=m_combo_to->GetSelection();
    wxString last_sel=m_combo_to->GetValue();
    m_combo_to->Clear();
    for(i=0;i<m_n;i++)
    {
      if(i!=sel_from)
//        m_combo_to->Append(wxString::Format(_T("x%d"),(i+1)));
      {
        wxString item=wxString::Format(_T("x%d"),(i+1));
        m_combo_to->Append(item);
        if(!has_sel)
        {
          if(!item.Cmp(last_sel))has_sel=true;
          else sel_to++;
        }
      }
    }
    if(!has_sel)sel_to=0;
//    if(has_sel)m_combo_to->SetValue(last_sel);
//std::cout<<"sel_to="<<sel_to<<"\n";
    m_combo_to->SetSelection(sel_to);
//    else m_combo_to->SetSelection(0);
//    m_combo_to->SetValue(last_sel);

  }else if(id==ID_COMBO_TO)
  {
  }
  else return;
  reset_combo();
}

void RotWidget::shuffle_button(wxCommandEvent& ev)
{
  if(m_rot->m_angle>0)return;
  wxCommandEvent e(EVT_CUBE_SHUFFLE,GetId());
  e.SetEventObject(this);
//  e.SetClientData(m_rot);
  m_parent->GetEventHandler()->ProcessEvent(e);
}
void RotWidget::restart_button(wxCommandEvent& ev)
{
  if(m_rot->m_angle>0)return;
  wxCommandEvent e(EVT_CUBE_RESTART,GetId());
  e.SetEventObject(this);
  m_parent->GetEventHandler()->ProcessEvent(e);
}

void RotWidget::dump()
{
}








//EVT_COMBOBOX(id_combo_fromvoid click_combo_from()
//EVT_COMBOBOX(id_combo_from,click_combo_from)

BEGIN_EVENT_TABLE(RotWidget, wxPanel)
EVT_COMBOBOX(-1,RotWidget::click_combo)
//EVT_BUTTON(-1,RotWidget::rot_button)
EVT_BUTTON(ID_ROT,RotWidget::rot_button)
EVT_BUTTON(ID_INV,RotWidget::rot_button)
EVT_BUTTON(ID_SHUFFLE,RotWidget::shuffle_button)
EVT_BUTTON(ID_RESTART,RotWidget::restart_button)
END_EVENT_TABLE()

