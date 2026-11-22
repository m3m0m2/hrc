// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#include <iostream>
#include <wx/app.h>
#include <wx/frame.h>
#include <wx/panel.h>
#include <wx/timer.h>
#include <wx/wxprec.h>

#include "hrc.hpp"

class DemoApp : public wxApp
{
    virtual bool OnInit();
};

class DemoMainFrame : public wxFrame
{
    enum
    {
        ID_TIMER,
        ID_TIMER2
    };

    HRC* m_hrc;
    Rotation* m_rot;

    wxTimer m_timer;
    int m_anim_dt; // animation time

    void rot_animation(wxTimerEvent& ev);

    void OnExit(wxCommandEvent& ev);

  public:
    void rotate(wxCommandEvent& ev);
    void shuffle(wxCommandEvent& ev);
    DemoMainFrame(const wxString& title);

  private:
    DECLARE_EVENT_TABLE()
};

IMPLEMENT_APP(DemoApp)

BEGIN_EVENT_TABLE(DemoMainFrame, wxFrame)
EVT_TIMER(ID_TIMER, DemoMainFrame::rot_animation)
EVT_MENU(wxID_EXIT, DemoMainFrame::OnExit)
END_EVENT_TABLE()

bool DemoApp::OnInit()
{
    if (!wxApp::OnInit())
        return false;
    wxString title = _T("HRC");

    DemoMainFrame* frame = new DemoMainFrame(title);
    frame->Show();
    return true;
}

void DemoMainFrame::OnExit(wxCommandEvent& ev)
{
    Close(true);
}

void DemoMainFrame::rot_animation(wxTimerEvent& ev)
{
    int i;
    int m_anim_dangle = 20;
    m_rot->m_angle += m_anim_dangle;
    if (m_rot->m_angle >= 89.9)
    {
        m_timer.Stop();
        m_hrc->rotate(m_rot);
        m_rot->m_angle = 0.0;
    }
}
void DemoMainFrame::rotate(wxCommandEvent& ev)
{
    // std::cout<<"DemoMainFrame::rotate\n";
    ///  m_rot=(Rotation*)ev.GetClientData();
    //  m_rot->dump();
    //  Rotation* rot;
    m_timer.Start(m_anim_dt);
}
void DemoMainFrame::shuffle(wxCommandEvent& ev)
{
    wxTimer mytimer(this);
    for (int i = 0; i < 11; i++)
    {
        m_rot->random(m_hrc->m_n, m_hrc->m_l);
        m_rot->dump();
        //    m_timer.Start(m_anim_dt/10);
        m_timer.Start(m_anim_dt / 3);
        //    while(m_rot->m_angle>0 || m_timer.IsRunning()){mytimer.Start(20,true);}
        // while(m_rot->m_angle>0 || m_timer.IsRunning()){::wxMilliSleep(20);}
        ::wxMilliSleep(20);
        while (m_rot->m_angle > 0)
        {
            ::wxMilliSleep(20);
        }
    }
    std::cout << "shuffle\n";
}

DemoMainFrame::DemoMainFrame(const wxString& title) : wxFrame(NULL, wxID_ANY, title,
                                                              wxPoint(0, 50), wxSize(1000, 700), // wxDefaultSize,
                                                              wxDEFAULT_FRAME_STYLE |
                                                                  wxNO_FULL_REPAINT_ON_RESIZE |
                                                                  wxCLIP_CHILDREN |
                                                                  wxTAB_TRAVERSAL),
                                                      m_timer(this, ID_TIMER)
{
    int n = 3, l = 3;
    m_hrc = new HRC(n, l);
    int_vector* cut = new int_vector;
    cut->reserve(n);
    int_vector* dir = new int_vector;
    dir->reserve(n);
    for (int i = 0; i < n; i++)
    {
        cut->push_back(0);
        dir->push_back(0);
    }
    m_rot = new Rotation(0, 0, *cut, *dir);
    m_rot->m_angle = 0.0;
}
