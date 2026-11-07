#if ! defined MAIN_FRAME_HPP
#define MAIN_FRAME_HPP

//#include "wx/wxprec.h"

#include <wx/app.h>
#include <wx/frame.h>
#include <wx/panel.h>

//#include "coord_widget.hpp"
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

//static const int ID_TIMER=1;
#include <wx/scrolwin.h>
#include <wx/event.h>
class MainFrame;
class ScrolledWindow: public wxScrolledWindow
{
    wxWindow* m_parent;

    void OnScrollRefresh(wxScrollWinEvent& e);
//    void OnScrollRefresh(wxScrollEvent& e);

    void OnEraseBackground(wxEraseEvent& event);
    void OnMouse(wxMouseEvent& event);
//  Refresh();
//  wxPaintEvent e;
//  render( e);
//  virtual void OnDraw(wxDC& dc);
void keyPressed(wxKeyEvent& event);
public:
    ScrolledWindow(wxWindow* parent);
private:
    DECLARE_EVENT_TABLE()
};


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
//  int m_shuf_dt;      //animation time

  int m_ncols;
//  int m_nrows;
//  int m_idxview;

  ScrolledWindow* m_container;   //container for views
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
  void rotate(wxCommandEvent& ev);
  void restart(wxCommandEvent& ev);
  void shuffle(wxCommandEvent& ev);
  //MainFrame(const wxString& title);
  void new_cube(int n,int l);
  void new_board();

  int m_time_shuf;
  int m_time_rot;
  int m_nshuf;

public:
  MainFrame();
  void do_layout();

  //called from DlgSettings
  void save_settings();
  void load_settings();
  void default_settings();
  int get_view_cols();
  int get_nshuf();
  int get_time_shuf();
  int get_time_rot();
  void set_view_cols(int val);
  void set_nshuf(int val);
  void set_time_shuf(int val);
  void set_time_rot(int val);


private:
  DECLARE_EVENT_TABLE()
};


#endif

