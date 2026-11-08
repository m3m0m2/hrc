//#include "wx/wxprec.h"


#include "config.hpp"

#include <wx/wx.h>
//#include <wx/app.h>
//for FileDialog
#include <wx/filedlg.h>
#include <wx/filename.h>

//wizard
#include <wx/wizard.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
//    #include "wx/frame.h"
    #include "wx/stattext.h"
    #include "wx/log.h"
    #include "wx/app.h"
    #include "wx/checkbox.h"
    #include "wx/checklst.h"
    #include "wx/msgdlg.h"
    #include "wx/radiobox.h"



//file io
#include <iostream>
#include <fstream>

//#include "arch.h"
//#if defined OS_LINUX
#include "macaddr.c"
//#error "cannot compile for this platform"

#include "wiztest.xpm"
//#include "wiztest2.xpm"


// xxd -i
#include "license.h"  /* defines license_txt */

//#include "socket.hpp"  /* defines license_txt */




#if 0
class MyApp: public wxApp
{
    virtual bool OnInit();
};

IMPLEMENT_APP(MyApp)
#endif

//////////// classes
class InstallWizard: public wxWizard
{
public:
  InstallWizard(Config* cfg);
  wxWizardPage* GetFirstPage() const {return m_page1;}
private:
  wxWizardPageSimple* m_page1;
};

#if 0
class Config
{
  wxConfig* m_cfg;
  bool m_hasconf;
  bool valid_id(wxString& s);
public:
  Config();
  bool has_conf();
  wxString get_id();

private:
};
#endif

//implementation
class Page2 : public wxWizardPageSimple
{
public:
  Page2(wxWizard* parent): wxWizardPageSimple(parent)
  {
    int i;
    int pointSize=9;
    wxBoxSizer* mainSizer=new wxBoxSizer(wxVERTICAL);
    wxString license;
    for(i=0;i<license_txt_len;i++)
      license+=license_txt[i];
    wxTextCtrl* txt=new wxTextCtrl(this,wxID_ANY,license,wxDefaultPosition,
                      wxSize(500,300),wxTE_READONLY|wxTE_MULTILINE|wxHSCROLL);
    wxFont font(pointSize,wxFONTFAMILY_MODERN,wxFONTSTYLE_NORMAL,wxFONTWEIGHT_NORMAL);
    txt->SetFont(font);
    txt->SetInsertionPoint(0);
//    txt->SetDefaultStyle(wxTextAttr(
    m_checkbox=new wxCheckBox(this,wxID_ANY,_T("I accept the license"));
    mainSizer->Add(txt,1,wxALL,5);
    mainSizer->Add(m_checkbox,0, // no vertical stretching
                   wxALL, 5); //border width
    SetSizer(mainSizer);
    mainSizer->Fit(this);
  }
  void OnPageChanging(wxWizardEvent& e)
  {
    if(e.GetDirection() && !m_checkbox->GetValue())
    {
      wxMessageBox(_T("You must agree to the license"),_T("Not allowed"),
                   wxICON_WARNING|wxOK,this);
      e.Veto();
    }
  }
private:
  wxCheckBox* m_checkbox;
  DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(Page2,wxWizardPageSimple)
  EVT_WIZARD_PAGE_CHANGING(wxID_ANY,Page2::OnPageChanging)
END_EVENT_TABLE()

class Page3 : public wxWizardPageSimple
{
public:
  Page3(wxWizard* parent,Config* cfg): wxWizardPageSimple(parent)
  {
    int i;
//    wxBoxSizer* mainSizer=new wxBoxSizer(wxVERTICAL);
    m_cfg=cfg;
    wxBoxSizer* mainSizer=new wxBoxSizer(wxHORIZONTAL);
    //wxTextCtrl* txt=new wxTextCtrl(this,wxID_ANY,_(""),wxDefaultPosition, wxSize(500,300),wxTE_READONLY|wxTE_MULTILINE|wxHSCROLL);

    wxStaticText *text = new wxStaticText(this, wxID_ANY,
                         _T("Activation user:"));
    m_user=new wxTextCtrl(this,wxID_ANY);

    mainSizer->Add(text,0,wxALL,5);
    mainSizer->Add(m_user,1,wxALL,5);
    SetSizer(mainSizer);
    mainSizer->Fit(this);
  }
  void OnPageChanging(wxWizardEvent& e)
  {
    if(e.GetDirection()) //try to connect to server
    {
      if(m_user->GetValue().Len()<1)
      {
        wxMessageBox(_T("You must enter your userid"),_T("Not allowed"),
                   wxICON_ERROR|wxOK,this);
        e.Veto();
        return;
      }
      wxString user=m_user->GetValue();
      wxString key=m_cfg->get_id();
#if 0
// DISABLE network registration
      Socket sock(user,key);
      //Socket sock(m_user->GetValue(),m_cfg->get_id());
      //Socket sock
      if(sock.m_err.Len()>0)
      {
        wxMessageBox(_T("Error: ")+sock.m_err,_T("Not allowed"),
                   wxICON_ERROR|wxOK,this);
        e.Veto();
        return;
      }
      wxMessageBox(_T("License succesfully registered"),_T("Success"),
                   wxOK,this);
      m_cfg->set_code(sock.m_code);
#endif
    }
  }
private:
//  wxString m_key;
  Config* m_cfg;
  wxTextCtrl* m_user;
  DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(Page3,wxWizardPageSimple)
  EVT_WIZARD_PAGE_CHANGING(wxID_ANY,Page3::OnPageChanging)
END_EVENT_TABLE()




InstallWizard::InstallWizard(Config* cfg)
        : wxWizard(NULL,wxID_ANY,_T("Activation Wizard"),
                   wxBitmap(wiztest_xpm),wxDefaultPosition,
                   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER)
{
    m_page1 = new wxWizardPageSimple(this);
    wxWizardPageSimple* page2=new Page2(this);
    wxWizardPageSimple* page3=new Page3(this,cfg);

    /* wxStaticText *text = */ new wxStaticText(m_page1, wxID_ANY,
             _T("Thanks for trying this software!\n")
             _T("\n")
             _T("Before using it you must follow these steps to complete the activation.\n")
             _T(" 1. Accept the license.\n")
             _T(" 2. Type the same userid you used for buying the license.\n")
             _T(" 3. After checking the authorization the activation will complete.\n")
             _T("You can skip these steps pressing Cancel, so you can have a preview of the game.\n")
,
             wxPoint(5,5)
        );


   m_page1->SetNext(page2);
   page2->SetNext(page3);
   page2->SetPrev(m_page1);
   page3->SetNext(NULL);
   page3->SetPrev(page2);
   GetPageAreaSizer()->Add(m_page1);
}





//BEGIN_EVENT_TABLE(MainFrame, wxFrame)
//END_EVENT_TABLE()

#if 0
bool MyApp::OnInit()
{
  if(!wxApp::OnInit())
    return false;
  wxString title=_T("HRC");

  Config* cfg=new Config();
  std::cout<<"config done\n";
  cfg->get_id();
//  exit(0);
  return false; //exit
//  return true;
}
#endif

Config::Config()
{
  m_reg=false;
  m_cfg=new wxConfig(_("hrc_cfg"));
//  m_hasconf=false;

//  std::cout<<"m_cfg="<<m_cfg<<"\n";

//  if(m_cfg==NULL) return;
  wxString key;
//  wxString id;
//  id=get_id();

  //if(! m_cfg->Read(_("key"),&key))
  if(! m_cfg->Read(_("/App/key"),&key))
  {
// std::cout<<"dbg1 key="<<key.mb_str()<<"\n";
    //InstallWizard wiz=InstallWizard();
//    InstallWizard wiz();

    InstallWizard wiz(this);
    wiz.RunWizard(wiz.GetFirstPage());
//    wiz->ShowPage(wiz->GetFirstPage());
//    wiz->Show(true);
  }
//  m_hasconf=true;
  if(match())m_reg=true;
//  std::cout<<"key="<<key.mb_str()<<"\n";
  else if(has_conf() && !m_reg)
  {
    wxMessageBox(_T("Error: Invalid license. You must buy a valid license\n")
                 _T("at http://g1ld0.is-a-geek.net/hrc\n") ,_T("Fatal Error"),
                   wxICON_ERROR|wxOK);
    exit(1);
  }
}
bool Config::match()
{
  wxString key;
  wxString id;
  if(! m_cfg->Read(_("/App/key"),&key))
    return false;
  id=get_id();
  wxString encoded;
  char codes[20];
  int i;
  for(i=0;i<12;i++)
    codes[i]=id.GetChar(i);
  for(i=12;i<18;i++)
    codes[i]= 'a'+i-12;
  for(i=18;i<20;i++)
    codes[i]= '8'+i-18;
  for(i=0;i<20;i++)
  {
    int ito=(10+3*i)%20;
    int tmp;
    tmp=codes[ito];
    codes[ito]=codes[i];
    codes[i]=tmp;
  }
  for(i=0;i<20;i++)
  {
    int tmp=codes[i]+3*(i+1);
    while((tmp>'9')&&(tmp<'a'))tmp+= 'a'-'0';
    while(tmp>'z')tmp-= 'z'-'a';
    codes[i]=tmp;
  }
  for(i=0;i<20;i++)
    encoded+= codes[i];

  return encoded==key;
}
void Config::set_code(wxString& code)
{
  m_reg=true;
  m_cfg->Write(_("/App/key"),code);
  m_cfg->Flush();
}


bool Config::has_conf()
{
  wxString key;
  return (m_cfg->Read(_("/App/key"),&key));
}
bool Config::is_reg()
{
  return m_reg;
}


bool Config::valid_id(wxString& s)
{
  int i;
  bool valid=false;
  if(s.Len()==12)
    for(i=0;i< s.Len()-1;i++)
      if(s[i]!=s[i+1])valid=true;
  if(!valid)
  {
    wxMessageBox(_T("Error: Network card not detected!\n")
                 _T("You must activate this software on a different machine\n")
                 _T("or contact the developer mm@g1ld0.it with\n")
                 _T("computer informations"),_T("Fatal Error"),
                   wxICON_ERROR|wxOK);
    exit(1);
  }
  return valid;
}
wxConfig* Config::get_cfg()
{
  return m_cfg;
}
wxString Config::get_id()
{
  int i;
  wxString r;
  unsigned char* mac=::get_id();
//  std::cout<<"mac="<<mac<<"\n";
  unsigned int val;
  unsigned char c;
  unsigned char mask;

  for(i=0;i<12;i++)
  {
    mask= (i%2)?0xf:0xf0;
    val=(mac[i/2] & mask);
    if((mask&1)==0)val=val>>4;
    if(val<10)c=val+'0';
    else c=val+'a'-10;
//std::cout<<"i="<<i<<" val="<<val<<" c="<<c<<"\n";
    r+=c;
  }
  valid_id(r);
//  std::cout<<"ret mac="<<std::string(r.mb_str())<<"\n";
//  std::cout<<"ret mac="<<r.mb_str()<<"\n";

  //TODO: swaps some digits

  return r;
}


