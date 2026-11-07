//#include "wx/wxprec.h"

#include <wx/app.h>
#include <wx/frame.h>
#include <wx/panel.h>
//#include "wx/sizer.h"

//#include "coord_widget.hpp"
#if 0
#include "rot_widget.hpp"
#include "hrc.hpp"
#include "view.hpp"
#include "view_frame.hpp"

#include "dialog.hpp"
#include "config.hpp"

//for FileDialog
#include <wx/filedlg.h>
#include <wx/filename.h>

//file io
#include <iostream>
#include <fstream>

#endif
#include "main_widget.hpp"

//static const int ID_TIMER=1;

class MyApp: public wxApp
{
    virtual bool OnInit();
};

#if 0
class MainFrame: public wxFrame
{
  enum
  {
    ID_CubeInfo=wxID_HIGHEST+1,ID_ViewCreate,ID_ViewColors,ID_Settings,ID_SHUF_TIMER,ID_ROT_TIMER
  };

  wxBoxSizer* m_sizer;
  HRC* m_hrc;
  Rotation* m_rot;
  RotWidget* m_rw; //widget of rotation commands
  wxTimer m_rot_timer;
  wxTimer m_shuf_timer; //shuffle timer
  float m_anim_dangle;  //animation
  int m_anim_dt;      //animation time
  int m_shuf_dt;      //animation time

  int m_ncols;
//  int m_nrows;
  int m_idxview;

  wxScrolledWindow* m_container;   //container for views
  wxGridBagSizer* m_contsizer;

  void AddView(int_vector& view);

  void init();
  void rot_animation(wxTimerEvent& ev);
  void shuffle_animation(wxTimerEvent& ev);

  void OnExit(wxCommandEvent& ev);
  void OnAbout(wxCommandEvent& ev);
  void OnNew(wxCommandEvent& ev);
  void OnSave(wxCommandEvent& ev);
  void OnOpen(wxCommandEvent& ev);
  void OnCreateView(wxCommandEvent& ev);
  void OnInfo(wxCommandEvent& ev);
  void OnZoom(wxCommandEvent& ev);
  void OnColors(wxCommandEvent& ev);
  void OnSettings(wxCommandEvent& ev);

  void OnViewClose(wxCommandEvent& ev);
  void OnViewMoveX(wxCommandEvent& ev);
  void OnViewMoveY(wxCommandEvent& ev);

  void start_new(int n,int l);
  void reset_empty_cell();
public:
  void rotate(wxCommandEvent& ev);
  void restart(wxCommandEvent& ev);
  void shuffle(wxCommandEvent& ev);
  //MainFrame(const wxString& title);
  MainFrame();
  void new_cube(int n,int l);
  void new_board();

private:
  DECLARE_EVENT_TABLE()
};
#endif

IMPLEMENT_APP(MyApp)

BEGIN_EVENT_TABLE(MainFrame, wxFrame)
  EVT_COMMAND(-1,EVT_CUBE_ROTATION,MainFrame::rotate)
  EVT_COMMAND(-1,EVT_CUBE_RESTART,MainFrame::restart)
  EVT_COMMAND(-1,EVT_CUBE_SHUFFLE,MainFrame::shuffle)
  EVT_TIMER(ID_SHUF_TIMER,MainFrame::shuffle_animation)
  EVT_TIMER(ID_ROT_TIMER,MainFrame::rot_animation)
  EVT_MENU(wxID_EXIT,MainFrame::OnExit)
  EVT_MENU(wxID_ABOUT,MainFrame::OnAbout)
  EVT_MENU(wxID_NEW,MainFrame::OnNew)
  EVT_MENU(wxID_SAVE,MainFrame::OnSave)
  EVT_MENU(wxID_OPEN,MainFrame::OnOpen)
  EVT_MENU(wxID_ZOOM_IN,MainFrame::OnZoom)
  EVT_MENU(wxID_ZOOM_OUT,MainFrame::OnZoom)
  EVT_MENU(ID_ViewColors,MainFrame::OnColors)
  EVT_MENU(ID_Settings,MainFrame::OnSettings)
  EVT_MENU(ID_ViewCreate,MainFrame::OnCreateView)
  EVT_MENU(ID_CubeInfo,MainFrame::OnInfo)
  EVT_COMMAND(-1,EVT_VIEW_CLOSE,MainFrame::OnViewClose)
  EVT_COMMAND(-1,EVT_VIEW_MOVEX,MainFrame::OnViewMoveX)
  EVT_COMMAND(-1,EVT_VIEW_MOVEY,MainFrame::OnViewMoveY)
END_EVENT_TABLE()

bool MyApp::OnInit()
{
  if(!wxApp::OnInit())
    return false;

//  Config* cfg=NULL;
  global_cfg=NULL;
//  do
//  {
    wxString msg=wxString(_T("Warning: up to now you haven't registered the software,\n"))+
                 wxString(_T("only a reduced set of commands will be available."));
    if(global_cfg)delete global_cfg;
    global_cfg=new Config();
    if(!global_cfg->is_reg())
      wxMessageBox(msg, _("Not Registered"), wxICON_EXCLAMATION);

///  }while(!global_cfg->is_reg());
//  std::cout<<"config done\n";

  MainFrame* frame=new MainFrame;
  frame->Show();
  return true;
}

BEGIN_EVENT_TABLE(ScrolledWindow,wxScrolledWindow)
//EVT_KEY_DOWN(ScrolledWindow::keyPressed)
//EVT_SCROLLWIN(ScrolledWindow::OnScrollRefresh)
//EVT_COMMAND_SCROLL_CHANGED(ScrolledWindow::OnScrollRefresh)
//EVT_SCROLL_CHANGED(ScrolledWindow::OnScrollRefresh)
//EVT_LEFT_UP(ScrolledWindow::OnMouse)
//EVT_ERASE_BACKGROUND(ScrolledWindow::OnEraseBackground)
END_EVENT_TABLE()

ScrolledWindow::ScrolledWindow(wxWindow* parent): wxScrolledWindow(parent),m_parent(parent)
{
    SetBackgroundColour(*wxWHITE);

//GetWindowStyleFlag
  SetWindowStyleFlag(wxFULL_REPAINT_ON_RESIZE);
//  SetWindowStyleFlag(wxNO_FULL_REPAINT_ON_RESIZE);
//  SetWindowStyleFlag(wxBORDER_SIMPLE);
//  SetWindowStyleFlag(wxCLIP_CHILDREN);
}
#if 0
void ScrolledWindow::OnDraw(wxDC& dc)
{
  GetSizer()->Layout();
  Layout();
 wxMessageBox(_("OnDraw"), _("Debug"), wxOK, this);
  wxColour backgroundColour = GetBackgroundColour();
    if (!backgroundColour.Ok())
        backgroundColour =
            wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);

    dc.SetBrush(wxBrush(backgroundColour));
    dc.SetPen(wxPen(backgroundColour, 1));

    wxRect windowRect(wxPoint(0, 0), GetClientSize());

    // We need to shift the client rectangle to take into account
    // scrolling, converting device to logical coordinates
    CalcUnscrolledPosition(windowRect.x, windowRect.y,
                           & windowRect.x, & windowRect.y);
    dc.DrawRectangle(windowRect);



  wxScrolledWindow::OnDraw(dc);

}
#endif
void ScrolledWindow::keyPressed(wxKeyEvent& event)
{
}
void ScrolledWindow::OnMouse(wxMouseEvent& event)
{
    m_parent->Refresh();
}

void ScrolledWindow::OnEraseBackground(wxEraseEvent& event)
{

//   wxSizer* sz=GetSizer();
//   sz->Layout();
//    event.Skip();

//    Refresh();
//  m_parent->Refresh();
   wxSizer* sz=GetSizer();
 //  sz->Layout();
//   ((MainFrame*)m_parent)->do_layout();
   wxSizerItem* it;
   int i;
   while( (it=sz->GetItem((size_t)i))!=NULL)
   {
     wxWindow* w=it->GetWindow();
     if(w!=NULL)w->Refresh();
     i++;
   }
   // event.Skip();
}
void ScrolledWindow::OnScrollRefresh(wxScrollWinEvent& e)
//void ScrolledWindow::OnScrollRefresh(wxScrollEvent& e)
{
//    Freeze();Thaw();
//   wxSizer* sz=GetSizer();
//   sz->Layout();
//   Refresh();
//   ((MainFrame*)m_parent)->do_layout();
   wxSizer* sz=GetSizer();
   sz->Layout();
//   ((MainFrame*)m_parent)->do_layout();
   wxSizerItem* it;
   int i;
   while( (it=sz->GetItem((size_t)i))!=NULL)
   {
     wxWindow* w=it->GetWindow();
     if(w!=NULL)w->Refresh();
     i++;
   }
    e.Skip();
//    m_parent->Refresh();
}


void MainFrame::do_layout()
{
//  m_container->SetVirtualSize(m_container->GetBestVirtualSize());
//m_container->FitInside();
//  Refresh();
  Layout();
  m_container->Layout();
  m_container->FitInside();
  Refresh();
}

void MainFrame::OnViewClose(wxCommandEvent& ev)
{
//std::cout<<"MainFrame close view\n";
//std::cout<<"t1\r\n";
  ViewFrame* vf=(ViewFrame*)ev.GetEventObject();
  m_contsizer->Detach(vf);
//std::cout<<"t2\r\n";
  if(vf==NULL)return;
    vf->Close();
//    wxMessageBox(_("test1"), _("Debug"), wxICON_EXCLAMATION);
//  vf->Destroy();
  vf->Hide();
//  wxMessageBox(_("test2"), _("Debug"), wxICON_EXCLAMATION);
//  Layout();
//  delete vf;
  m_contsizer->Layout();
  Layout(); //m_container->Refresh();
//  AddPendingEvent(wxSizeEvent(GetSize()));
//std::cout<<"t3\n";
//  do_layout();
m_container->FitInside();
//  Refresh();
//std::cout<<"t4\n";
}
void MainFrame::OnViewMoveX(wxCommandEvent& ev)
{
  int cmd=ev.GetInt();
//std::cout<<"MainFrame view movex "<<cmd<<"\n";
  ViewFrame* vf_from=(ViewFrame*)ev.GetEventObject();
  wxGBSizerItem* item_from=m_contsizer->FindItem(vf_from);
  if(item_from==NULL)return;
  wxGBPosition pos_from=item_from->GetPos();
  wxGBPosition pos_to=pos_from;
  pos_to.SetCol(pos_to.GetCol()+cmd);
  if(pos_to.GetCol()<0)pos_to.SetCol(0);
  if(pos_to==pos_from)return;
  wxGBSizerItem* item_to=m_contsizer->FindItemAtPosition(pos_to);
  ViewFrame* vf_to=NULL;
  if(item_to!=NULL)
  {
    vf_to=(ViewFrame*)item_to->GetWindow();
    m_contsizer->Detach(vf_to);
  }
  m_contsizer->Detach(vf_from);
  m_contsizer->Add(vf_from,pos_to);
  if(item_to!=NULL)
  {
    m_contsizer->Add(vf_to,pos_from);
  }
//  m_contsizer->Layout();
//  Layout();m_container->Refresh();
//  Refresh();
//  reset_empty_cell();
  do_layout();
}
void MainFrame::OnViewMoveY(wxCommandEvent& ev)
{
  int cmd=ev.GetInt();
  ViewFrame* vf_from=(ViewFrame*)ev.GetEventObject();
//std::cout<<"MainFrame view movey "<<cmd<<"\n";
  wxGBSizerItem* item_from=m_contsizer->FindItem(vf_from);
  if(item_from==NULL)return;
  wxGBPosition pos_from=item_from->GetPos();
  wxGBPosition pos_to=pos_from;
  pos_to.SetRow(pos_to.GetRow()+cmd);
  if(pos_to.GetRow()<0)pos_to.SetRow(0);
  if(pos_to==pos_from)return;
  wxGBSizerItem* item_to=m_contsizer->FindItemAtPosition(pos_to);
  ViewFrame* vf_to=NULL;
  if(item_to!=NULL)
  {
    vf_to=(ViewFrame*)item_to->GetWindow();
    m_contsizer->Detach(vf_to);
  }
  m_contsizer->Detach(vf_from);
  m_contsizer->Add(vf_from,pos_to);
  if(item_to!=NULL)
  {
    m_contsizer->Add(vf_to,pos_from);
  }
//  m_contsizer->Layout();
//  Layout();m_container->Refresh();
// Refresh();
//  ProcessEvent(wxSizeEvent(GetSize()));
  do_layout();
}

void MainFrame::OnSettings(wxCommandEvent& ev)
{
  DlgSettings* dlg=new DlgSettings(this);
  int ret=dlg->ShowModal();
}

void MainFrame::OnColors(wxCommandEvent& ev)
{
//std::cout<<"OnColors()\n";
  DlgColors* dlg=new DlgColors(this);
  //int ret=dlg->ShowModal();
  int ret=dlg->Show(true);
//std::cout<<"dlg ret="<<ret<<"\n";

}

void MainFrame::OnCreateView(wxCommandEvent& ev)
{
  DlgNewView* dlg=new DlgNewView(this,*m_hrc);
//  std::cout<<"dlg new cube\n";
  if(dlg->ShowModal()==wxID_OK)
  {
//    std::cout<<"n="<<dlg->m_n<<" l="<<dlg->m_l<<"\n";
//    std::cout<<"ok\n";
    int_vector* view=dlg->value();
//std::cout<<"view size="<<view->size()<<"\n";
//std::cout<<"hrc->n="<<m_hrc->m_n<<" hrc->l="<<m_hrc->m_l<<"\n";
    AddView(*view);
    delete(view);
  }
  dlg->Destroy();
//  Update();
  Layout();
  m_container->Layout();
}
void MainFrame::OnExit(wxCommandEvent& ev)
{
  Close(true);
}
void MainFrame::OnAbout(wxCommandEvent& ev)
{
  DlgAbout* dlg=new DlgAbout(this);
  dlg->Show();

  return;
  wxString str=_("Hyper Rubik Cube ")+hrc_version+_("\nA game of Rubik Cube with 3 or more dimensions.\n")+
               _("Developer: Mauro Meneghin mm@g1ld0.it\n")+
               _("http://g1ld0.is-a-geek.net/hrc");
//               _("(c) Copyright 2009, Mauro Meneghin mm@g1ld0.it");
  wxMessageBox(str, _("About HRC"), wxOK, this);
//  wxMessageBox(_("Hyper Rubik Cube\nA game of Rubik Cube with 3 or more dimensions.\n(c) Copyright 2009, Mauro Meneghin mm@g1ld0.it"), _("About HRC"), wxOK, this);
}
void MainFrame::OnInfo(wxCommandEvent& ev)
{
  DlgInfo* dlg=new DlgInfo(this,*m_hrc);
//  std::cout<<"dlg new cube\n";
  dlg->ShowModal(); //!=wxID_OK)

  dlg->Destroy();
}

void MainFrame::reset_empty_cell()
{
  int cols,rows;
  int i,j;

  cols=m_contsizer->GetCols();
  rows=m_contsizer->GetRows();

  for(i=0;i<rows;i++)
    for(j=0;j<cols;j++)
    {
      wxGBSizerItem* item=m_contsizer->FindItemAtPosition(wxGBPosition(i,j));
      if(item!=NULL)
      {
        ViewFrame* view=(ViewFrame*)item->GetWindow();
        if(view!=NULL)
        {
          wxSize sz=view->GetBestSize();
          m_contsizer->SetEmptyCellSize(sz);
          int scroll=sz.x/3;
          if(scroll<10)scroll=10;
          if(scroll>50)scroll=50;
          //m_container->SetScrollRate(scroll,scroll);
//          m_contsizer->Layout();
//          m_container->Layout();
//          m_container->Update();
          Refresh();
          j=cols;i=rows;break;
        }
      }
}


}
void MainFrame::OnZoom(wxCommandEvent& ev)
{
  bool bigger=false;
  if(ev.GetId()==wxID_ZOOM_IN)bigger=true;
  int cols,rows;
  int i,j;

  cols=m_contsizer->GetCols();
  rows=m_contsizer->GetRows();

/*
  wxGBPosition pos;
  for(i=0;i<rows;i++)
    for(j=0;j<cols;j++)
    {
  wxGBSizerItem* item;
      item=m_contsizer->FindItemAtPosition(wxGBPosition(i,j));
      if(item!=NULL)
      {
        ViewFrame* v=(ViewFrame*)
      }
      wxSizerItem* item=m_contsizer->GetItem(i);
      if(item!=NULL)view=(View*)item->GetWindow();
    }
*/
//  m_rw->SetFocus();

  for(i=0;i<rows;i++)
    for(j=0;j<cols;j++)
    {
//std::cout<<"i="<<i<<" j="<<j<<"\n";
      wxGBSizerItem* item=m_contsizer->FindItemAtPosition(wxGBPosition(i,j));
      if(item!=NULL)
      {
//std::cout<<"item\n";
        ViewFrame* view=(ViewFrame*)item->GetWindow();
        if(view!=NULL)
        {
//std::cout<<"view\n";
          view->zoom(bigger);
//          wxSize sz=view->GetBestSize();
//          m_contsizer->SetEmptyCellSize(sz.Width(),sz.Height());
        }
      }
    }
  //m_contsizer->SetEmptyCellSize(wxSize(100,100));
/*
  for(i=0;i<rows*cols;i++)
  {
    wxSizerItem* item=m_contsizer->GetItem(i);
    if(item!=NULL)
    {
      ViewFrame* view=(ViewFrame*)item->GetWindow();
      if(view!=NULL)
        view->zoom(bigger);
//      view->Refresh();
    }
  }
*/
//  m_contsizer->RecalcSizes();
///  m_contsizer->Layout();
//  m_container->Fit();
//  Resize();
///  Refresh();

//  m_container->SetScrollbars(20,20,50,50);
  //wxSize sz=GetClientSize();
  //wxSizeEvent e(sz);
//  GetEventHandler()->ProcessEvent(e);
  //m_container->GetEventHandler()->ProcessEvent(e);
//  GetEventHandler()->AddPendingEvent(e);
//  Refresh();
//  Update();
  Layout();
//  Refresh();
//  Update();
  reset_empty_cell();


  do_layout();
//  Refresh();
//  wxSize sz=GetSize();
//  SetSize(sz);
  //Layout();
  //Refresh();
//  Update();
//  GetEventHandler()->AddPendingEvent(e);

  //m_container->Refresh();
  //SetFocus();
//  m_container->Refresh();
///  Refresh();
//   Refresh(false);
//  Refresh();
//  SetFocus();
//  Update();
  //m_container->Refresh();

#if 0
  for(i=0;i<rows*cols;i++)
  {
    wxSizerItem* item=m_contsizer->GetItem(i);
    if(item!=NULL)
    {
      ViewFrame* view=(ViewFrame*)item->GetWindow();
      view->Layout();
//      view->Refresh();
//      view->Update();
//      wxPaintEvent e;
//      view->render(e);
//      view->Show();//Refresh();
    }
  }
#endif
#if 0
  wxKeyEvent evt(wxEVT_CHAR);
  //wxKeyEvent ev(wxEVT_KEY_DOWN);
  evt.m_shiftDown=true;
  GetEventHandler()->AddPendingEvent(evt);
  //GetEventHandler()->AddPendingEvent((wxEvent)wxKeyEvent(wxEVT_CHAR));
#endif


}
void MainFrame::OnNew(wxCommandEvent& ev)
{
  DlgNewCube* dlg=new DlgNewCube(this);
//  std::cout<<"dlg new cube\n";
  int n,i;
  if(dlg->ShowModal()!=wxID_OK)
  {
    dlg->Destroy();
    return;
  }
  n=dlg->m_n;
  start_new(dlg->m_n,dlg->m_l);
  dlg->Destroy();
  if(n>2 && n<5)
  {
    int_vector view; //=cw->int_value();
    for(i=0;i<n;i++)
      view.push_back(0);
    AddView(view);
  }
}
void MainFrame::start_new(int n,int l)
{
//  std::cout<<"n="<<dlg->m_n<<" l="<<dlg->m_l<<"\n";

  //destroy all old views
/*
  int i;
  for(i=0;i<m_idxview;i++)
  {
    View* v=m_contsizer->Add(vf,wxGBPosition(m_idxview/m_ncols,m_idxview%m_ncols));
    m_contsizer->Remove(v);
    v->Destroy();
  }
*/
  new_cube(n,l);
//  global_colors.alloc(19);
  new_board();
//  wxString title=wxString::Format(_T("HRC: Cube %d^%d"),l,n);
//  SetTitle(title);
#if 0
  m_contsizer->Clear(true);
  m_idxview=0;
  RotWidget* new_rw=new RotWidget(this,dlg->m_n,dlg->m_l);
  m_sizer->Replace(m_rw,new_rw);
  m_rw->Destroy();
  m_rw=new_rw;

  m_rot=m_rw->get_rot();

  dlg->Destroy();
  Layout();
#endif
}
//after creating a new m_hrc
void MainFrame::new_board()
{
  m_contsizer->Clear(true);
  //m_contsizer->SetEmptyCellSize(wxSize(100,100));
//  m_idxview=0;
  RotWidget* new_rw=new RotWidget(this,m_hrc->m_n,m_hrc->m_l);
  wxString title=wxString::Format(_T("HRC: Cube %d^%d"),m_hrc->m_l,m_hrc->m_n);
  SetTitle(title);
  if(m_rw!=NULL)
  {
    m_sizer->Replace(m_rw,new_rw);
    m_rw->Destroy();
  }else
  {
    m_sizer->Add(new_rw,0,wxEXPAND|wxALIGN_BOTTOM);
  }
  m_rw=new_rw;
  m_rot=m_rw->get_rot();
  global_colors.alloc(m_hrc->info_2Dboundaries()+1);
  Layout();
}
void MainFrame::OnSave(wxCommandEvent& ev)
{
//  wxFileDialog dlg(this);
  wxFileDialog dlg(this,_("Save as"),_(""),_(""),_("*.*"),wxFD_SAVE);
  dlg.SetWildcard(_("Cube files (*.cube)|*.cube|All files (*)|*"));
//  dlg.SetWildcard(_("Cube files (*.cube)|All files (*.*)"));
  if(dlg.ShowModal()!=wxID_OK)return;
//  std::cout<<"save as "<<dlg.GetFilename().c_str()<<"\n";
//  std::cout<<"save as "<<dlg.GetFilename().ToAscii()<<"\n";
//  std::cout<<"save as "<<dlg.GetFilename().mb_str()<<"\n";
//  std::cout<<"dir "<<dlg.GetDirectory().c_str()<<"\n";
//  std::cout<<"dir "<<dlg.GetDirectory().ToAscii()<<"\n";
//  std::cout<<"dir "<<dlg.GetDirectory().mb_str()<<"\n";
//  std::cout<< *m_hrc;
//  m_hrc->out(std::cout);
  wxString filename=dlg.GetFilename();
//  std::cout<<"filter idx="<<dlg.GetFilterIndex()<<"\n";
  int pos=filename.rfind(_(".cube")); //+5-filename.Len();
//std::cout<<"pos="<<pos<<"\n";
  //if(dlg.GetFilterIndex()==0&& !filename.EndsWith(_(".cube")))
  if(dlg.GetFilterIndex()==0&& (pos<0||pos+5-filename.Len()!=0))
  {

//std::cout<<"filename1:"<<filename.mb_str()<<"\n";
    filename+= _(".cube");
//std::cout<<"filename2:"<<filename.mb_str()<<"\n";
  }

//  wxFileName fn(dlg.GetDirectory(),dlg.GetFilename());
  wxFileName fn(dlg.GetDirectory(),filename);
  if(fn.FileExists())
  {
std::cout<<"warning file exists, overwriting\n";
  }
  std::ofstream file;//(fn.GetFullPath().mb_str());
  file.open(fn.GetFullPath().mb_str());
  m_hrc->out(file);
  file.close();
//std::cout<<"test\n";
}
void MainFrame::OnOpen(wxCommandEvent& ev)
{
  wxFileDialog dlg(this,_("Open"),_(""),_(""),_("*.*"),wxFD_OPEN);
  dlg.SetWildcard(_("Cube files (*.cube)|*.cube|All files (*)|*"));
  if(dlg.ShowModal()!=wxID_OK)return;
  wxFileName fn(dlg.GetDirectory(),dlg.GetFilename());
  if(!fn.FileExists())
  {
std::cout<<"warning file "<<fn.GetFullPath().mb_str()<<" doesn't exists\n";
  return;
  }
  std::ifstream file;//(fn.GetFullPath().mb_str());
  file.open(fn.GetFullPath().mb_str(),std::ios::in);
  if(!file.is_open())
  {
std::cout<<"warning cannot read file "<<fn.GetFullPath().mb_str()<<"\n";
  return;
  }
  m_hrc=HRC::in(file);
  file.close();
//std::cout<<"test\n";
//  m_hrc->out(std::cout);
  new_board();

  int i,n=m_hrc->m_n;
    if(n>2 && n<5)
  {
    int_vector view; //=cw->int_value();
    for(i=0;i<n;i++)
      view.push_back(0);
    AddView(view);
  }

}

void MainFrame::shuffle_animation(wxTimerEvent& ev)
{
//  int n_shuffles=5;
  static int counter=0;
  if(counter>=m_nshuf)
  {
    m_shuf_timer.Stop();
    counter=0;
    m_anim_dt=m_time_rot; //200
    return;
  }
  if(m_rot->m_angle>0 || m_rot_timer.IsRunning())return;
  counter++;
  m_rot->random(m_hrc->m_n,m_hrc->m_l);
//  m_rot->dump();
  m_anim_dt=m_time_shuf; //100
  wxCommandEvent e;
  rotate(e);
}

void MainFrame::rot_animation(wxTimerEvent& ev)
{
  int i;
  m_rot->m_angle+=m_anim_dangle;
  if(m_rot->m_angle>=89.9)
  {
    m_rot_timer.Stop();
    m_hrc->rotate(m_rot);
    m_rot->m_angle=0.0;
  }
/*
  else
  {
    for(i=0;i<m_idxview;i++)
    {
      View* view=NULL;
      wxSizerItem* item=m_contsizer->GetItem(i);
      if(item!=NULL)view=(View*)item->GetWindow();
      if(view!=NULL)
         view->apply_rot(m_rot);
    }
  }
*/
//std::cout<<"rot_animation angle="<<m_rot->m_angle<<"\n";
  Refresh();
}
void MainFrame::rotate(wxCommandEvent& ev)
{
//std::cout<<"MainFrame::rotate\n";
///  m_rot=(Rotation*)ev.GetClientData();
//  m_rot->dump();
//  Rotation* rot;
  m_rot_timer.Start(m_anim_dt);
}
void MainFrame::restart(wxCommandEvent& ev)
{
//std::cout<<"restart\n";
  m_hrc->init_colors();
//  Layout();
  Refresh();
}
void MainFrame::shuffle(wxCommandEvent& ev)
{
  //m_shuf_timer.Start(m_shuf_dt);
  m_shuf_timer.Start(m_time_shuf);
  //m_shuf_timer.Start(3*m_anim_dt);
/*
  int i;
  wxTimer mytimer(this);
  for(i=0;i<11;i++)
  {
    m_rot->random(m_hrc->m_n,m_hrc->m_l);
    m_rot->dump();
//    m_timer.Start(m_anim_dt/10);
    m_timer.Start(m_anim_dt/3);
//    while(m_rot->m_angle>0 || m_timer.IsRunning()){mytimer.Start(20,true);}
   //while(m_rot->m_angle>0 || m_timer.IsRunning()){::wxMilliSleep(20);}
    ::wxMilliSleep(20);
    while(m_rot->m_angle>0){::wxMilliSleep(20);}
  }
*/
//std::cout<<"shuffle\n";
}




void MainFrame::AddView(int_vector& view)
{

  int cols=m_contsizer->GetCols();
  int rows=m_contsizer->GetRows();
  int i,j;

  ViewFrame* vf=new ViewFrame(m_container,*m_hrc,view);
//  ViewFrame* vf=new ViewFrame(this,*m_hrc,view);
  vf->set_rot(m_rot);

  for(i=0;i<rows;i++)
    for(j=0;j<cols;j++)
    {
      wxGBSizerItem* item=m_contsizer->FindItemAtPosition(wxGBPosition(i,j));
      if(item!=NULL)
      {
        ViewFrame* vfsz=(ViewFrame*)item->GetWindow();
        if(vfsz!=NULL)
        {
          wxSize sz=vfsz->GetBestSize();
          vf->SetPixel(sz.x);
          i=rows;j=cols;
          break;
        }
      }
    }

  if(cols<m_ncols)cols=m_ncols;

  i=rows-1;
  if(i<0)i=0;

  for(j=cols-1;j>=0;j--)
  {
    wxGBSizerItem* item=m_contsizer->FindItemAtPosition(wxGBPosition(i,j));
    if(item!=NULL)break;
  }
  if(j==cols-1)
    m_contsizer->Add(vf,wxGBPosition(i+1,0));
  else
    m_contsizer->Add(vf,wxGBPosition(i,j+1));
//  m_contsizer->Layout();
  do_layout();
  //vf_to=(ViewFrame*)item_to->GetWindow();
//  m_contsizer->Add(vf,wxGBPosition(m_idxview/m_ncols,m_idxview%m_ncols));
//  m_idxview++;
}


MainFrame::MainFrame()://const wxString& title):
              wxFrame(NULL, wxID_ANY, _T("HRC"),//title,
                      wxPoint(0, 50), wxSize(1000,700), //wxDefaultSize,
                      wxDEFAULT_FRAME_STYLE |
                      wxNO_FULL_REPAINT_ON_RESIZE |
                      wxCLIP_CHILDREN |wxWANTS_CHARS),
	      m_hrc(NULL),m_rot_timer(this,ID_ROT_TIMER),m_shuf_timer(this,ID_SHUF_TIMER)
{
///  m_ncols=3;
//  m_nrows=0;
///  m_idxview=0;

  m_anim_dangle=10;  //animation
  m_anim_dt=200;      //animation time
  load_settings();
//  m_shuf_dt=200;      //animation time
  init();
//  m_hrc->dump();

  //SetIcon(wxIcon(wxString(icon_xpm),wxBITMAP_TYPE_XPM));
//  SetIcon(wxIcon(wxString(img_icon),wxBITMAP_TYPE_XPM));
  SetIcon(wxIcon(icon_xpm));

//  SetIcon(wxICON(img_icon));

  wxMenuBar* mb=new wxMenuBar;
  wxMenu* cube_menu=new wxMenu;
//  cube_menu->Append(ID_CubeNew,_("New..."));
  cube_menu->Append(wxID_NEW,_("&New\tCtrl-N"));
//  cube_menu->Append(ID_CubeSave,_("Save..."));
  cube_menu->Append(wxID_SAVE,_("&Save as\tCtrl-S"));
//  cube_menu->Append(ID_CubeOpen,_("Open..."));
  cube_menu->Append(wxID_OPEN,_("&Open\tCtrl-O"));
  cube_menu->Append(ID_CubeInfo,_("Info..."));
  cube_menu->AppendSeparator();
  cube_menu->Append(wxID_EXIT,_("E&xit\tCtrl-X"));
  wxMenu* view_menu=new wxMenu;
  view_menu->Append(ID_ViewCreate,_("Add &View...\tCtrl-V"));
  view_menu->Append(ID_ViewColors,_("&Colors...\tCtrl-C"));
  view_menu->AppendSeparator();
  view_menu->Append(wxID_ZOOM_IN,_("Zoom In\tCtrl++"));
  view_menu->Append(wxID_ZOOM_OUT,_("Zoom Out\tCtrl+-"));
  view_menu->AppendSeparator();
  view_menu->Append(ID_Settings,_("Se&ttings...\tCtrl-T"));
//  view_menu->Append(wxID_SETUP,_("Se&ttings...\tCtrl-T"));
  wxMenu* help_menu=new wxMenu;
  help_menu->Append(wxID_ABOUT,_("About..."));
  mb->Append(cube_menu,_("&Cube"));
  mb->Append(view_menu,_("&View"));
  mb->Append(help_menu,_("&Help"));

  SetMenuBar(mb);

//  CreateStatusBar();
//  GetStatusBar()->SetStatusText(_("Ready"));
  SetMinSize(wxSize(400,500));


  m_sizer = new wxBoxSizer(wxVERTICAL);

  m_container=new ScrolledWindow(this);
  m_sizer->Add(m_container,1,wxEXPAND);

  m_contsizer = new wxGridBagSizer();
  m_container->SetAutoLayout(true);
  m_container->SetSizer(m_contsizer);

  m_container->SetScrollbars(20,20,50,50);
  //SetSizer(m_sizer);

  m_rw=NULL;
  int n=4,l=3;
#if 0
  new_cube(n,l);
//  global_colors.alloc(19);
  global_colors.alloc(m_hrc->info_2Dboundaries()+1);
#endif
  start_new(n,l);
//  global_colors.dump();

//  CoordWidget* cw=new CoordWidget(this,n,l);

///  sizer->Add(cw, 1, wxEXPAND);
//  sizer->Add(vf, 1, wxEXPAND);
  //wxScrolledWindow* sw=new wxScrolledWindow(this);
  //sw->SetScrollbars(20,20,50,50);

  /*m_rw=new RotWidget(this,n,l);
  m_rot=m_rw->get_rot();
  m_sizer->Add(m_rw,0,wxEXPAND|wxALIGN_BOTTOM);
*/
//  ViewFrame* vf=new ViewFrame(this,*m_hrc,view);
//  ViewFrame* vf=new ViewFrame(m_con,*m_hrc,view);

  int_vector view; //=cw->int_value();
  view.push_back(0);
  view.push_back(0);
  view.push_back(0);
  view.push_back(0);
  AddView(view);
  view[3]=l;
  AddView(view);
  view[2]=l;
  AddView(view);

//  wxSize sz=view->GetBestSize();
//  m_contsizer->SetEmptyCellSize(sz.Width(),sz.Height());

  reset_empty_cell();
  SetAutoLayout(true);
  SetSizer(m_sizer);
  m_sizer->Fit(this);
  m_sizer->SetSizeHints(this);
  load_settings();
  //Layout();


  if(!global_cfg->is_reg())
  {
view_menu->Enable(ID_Settings,false);
view_menu->Enable(ID_ViewColors,false);
cube_menu->Enable(wxID_NEW,false);
cube_menu->Enable(wxID_OPEN,false);
m_rw->disable();
  }

//    frame->Show();
//  Layout();
//  Show();
//  SetWindowStyleFlag(wxFULL_REPAINT_ON_RESIZE);
//  Refresh();
}

void MainFrame::init()
{
  int argc = 1;
  char* argv[1] = { wxString((wxTheApp->argv)[0]).char_str() };

  //initialize glut, glut is used in drawText in globals
  glutInit(&argc, argv);
}

void MainFrame::new_cube(int n,int l)
{
  if(m_hrc!=NULL)
  {
    delete m_hrc;
    //destroy all views
  }
  m_hrc=new HRC(n,l);
}
/////////////////////

void MainFrame::save_settings()
{
//std::cout<<"saving settings\n";
  if(global_cfg==NULL)
    return;
  wxConfig* cfg=global_cfg->get_cfg();
  if(cfg==NULL)
    return;
  wxSize sz=GetSize();
  wxString key=_T("/Settings/FrameWidth");
  cfg->Write(key,sz.x);
  key=_T("/Settings/FrameHeight");
  cfg->Write(key,sz.y);
  key=_T("/Settings/ViewCols");
  cfg->Write(key,m_ncols);
  key=_T("/Settings/NShuf");
  cfg->Write(key,m_nshuf);
  key=_T("/Settings/TimeShuf");
  cfg->Write(key,m_time_shuf);
  key=_T("/Settings/TimeRot");
  cfg->Write(key,m_time_rot);

  cfg->Flush();
}
void MainFrame::load_settings()
{
  default_settings();
  if(global_cfg==NULL)return;
  wxConfig* cfg=global_cfg->get_cfg();
  if(cfg==NULL)
    return;
  int value;
  wxSize sz;
  wxString key=_T("/Settings/FrameWidth");
  if(cfg->Read(key,&sz.x))
  {
    key=_T("/Settings/FrameHeight");
    if(cfg->Read(key,&sz.y))
      SetSize(sz);
  }
  key=_T("/Settings/ViewCols");
  if(cfg->Read(key,&value))
    m_ncols=value;
  key=_T("/Settings/NShuf");
  if(cfg->Read(key,&value))
    m_nshuf=value;
  key=_T("/Settings/TimeShuf");
  if(cfg->Read(key,&value))
    m_time_shuf=value;
  key=_T("/Settings/TimeRot");
  if(cfg->Read(key,&value))
    m_time_rot=value;

  Refresh();
}

void MainFrame::default_settings()
{
  SetSize(wxSize(1000,700));
  m_ncols=3;
  m_nshuf=5;
  m_time_shuf=100;
  m_time_rot=200;
  Refresh();
}

int MainFrame::get_view_cols()
{
  return m_ncols;
}
int MainFrame::get_nshuf()
{
  if(m_rw==NULL)return 0;
  return m_nshuf;
}
int MainFrame::get_time_shuf()
{
  return m_time_shuf;
}
int MainFrame::get_time_rot()
{
  return m_time_rot;
}
void MainFrame::set_view_cols(int val)
{
  m_ncols=val;
}
void MainFrame::set_nshuf(int val)
{
  m_nshuf=val;
}
void MainFrame::set_time_shuf(int val)
{
  m_time_shuf=val;
}
void MainFrame::set_time_rot(int val)
{
  m_time_rot=val;
}

