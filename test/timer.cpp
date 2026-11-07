//#include "wx/wxprec.h"

#include <wx/app.h>
#include <wx/frame.h>
#include <wx/panel.h>

//file io
#include <iostream>
#include <fstream>

//static const int ID_TIMER=1;

class MyApp: public wxApp
{
    virtual bool OnInit();
};

class MainFrame: public wxFrame
{
  enum
  {
    ID_TIMER,ID_TIMER2
  };

  wxTimer m_timer;
  int m_anim_dt;      //animation time

  void rot_animation(wxTimerEvent& ev);

  void OnExit(wxCommandEvent& ev);

public:
  //void rotate(wxCommandEvent& ev);
  void shuffle(wxCommandEvent& ev);
  MainFrame(const wxString& title);

private:
  DECLARE_EVENT_TABLE()
};

IMPLEMENT_APP(MyApp)

BEGIN_EVENT_TABLE(MainFrame, wxFrame)
  EVT_TIMER(ID_TIMER,MainFrame::rot_animation)
  EVT_MENU(wxID_EXIT,MainFrame::OnExit)
END_EVENT_TABLE()

bool MyApp::OnInit()
{
  if(!wxApp::OnInit())
    return false;
  wxString title=_T("HRC");

  MainFrame* frame=new MainFrame(title);
  frame->Show();
  return true;
}

void MainFrame::OnExit(wxCommandEvent& ev)
{
  Close(true);
}

void MainFrame::rot_animation(wxTimerEvent& ev)
{
  int i;
  m_rot->m_angle+=m_anim_dangle;
  if(m_rot->m_angle>=89.9)
  {
    m_timer.Stop();
    m_hrc->rotate(m_rot);
    m_rot->m_angle=0.0;
  }
}
void MainFrame::rotate(wxCommandEvent& ev)
{
//std::cout<<"MainFrame::rotate\n";
///  m_rot=(Rotation*)ev.GetClientData();
//  m_rot->dump();
//  Rotation* rot;
  m_timer.Start(m_anim_dt);
}
void MainFrame::shuffle(wxCommandEvent& ev)
{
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
std::cout<<"shuffle\n";
}




MainFrame::MainFrame(const wxString& title):
              wxFrame(NULL, wxID_ANY, title,
                      wxPoint(0, 50), wxSize(1000,700), //wxDefaultSize,
                      wxDEFAULT_FRAME_STYLE |
                      wxNO_FULL_REPAINT_ON_RESIZE |
                      wxCLIP_CHILDREN |
                      wxTAB_TRAVERSAL),
	      m_timer(this,ID_TIMER)
{

}

