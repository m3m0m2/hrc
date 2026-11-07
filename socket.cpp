//#include "wx/wxprec.h"




//#include <wx/app.h>
//for FileDialog
//#include <wx/stream.h>
//#include <wx/protocol/http.h>
#include <wx/url.h>
#include <wx/datetime.h>
#include <wx/string.h>

//file io
#include <iostream>
#include <fstream>
 

#include "socket.hpp"


#if 0
class MyApp: public wxApp
{
    virtual bool OnInit();
};

IMPLEMENT_APP(MyApp)
#endif
 
//////////// classes
#if 0
class Socket
{
public:
  Socket(wxString& user,wxString& key);
  wxString m_err;
  wxString m_code;
//  wxString m_user;
  bool m_haserr;
private:
  void send_request(wxString& user,wxString& key);
  wxHTTP* m_http;
};
#endif

Socket::Socket(wxString& user,wxString& key)
{
  m_haserr=true;
  send_request(user,key);
  if(m_err.Len()>0)
std::cout<<"m_err="<<m_err.mb_str()<<"\n";
  if(m_code.Len()>0)
std::cout<<"m_code="<<m_code.mb_str()<<"\n";
}
void Socket::send_request(wxString& user,wxString& key)
{
//  wxString ret;
  int i;
//  wxString str(_("http://g1ld0.is-a-geek.net"));
  wxString webstr=wxString::Format(_T("http://g1ld0.is-a-geek.net/cgi-bin/hrc.pl?user=%s&key=%s"),user.c_str(),key.c_str());
  //wxURL url(_("http://g1ld0.is-a-geek.net"));
  wxURL url(webstr);
  if(url.GetError()==wxURL_NOERR)
  {
    wxInputStream* in;
    in=url.GetInputStream();

    int buf_size=1000;
    //char* buf=(char*)malloc(buf_size);
    char* buf=new char[buf_size];
    int sec=4;
    if(!in)
    {
      m_err=_T("Cannot read from socket");
      return;
    }
  wxTimeSpan span(0,0,4,0);
  wxDateTime expires=wxDateTime::Now();
  expires+=span;
  wxDateTime now;
  now=wxDateTime::Now();
  while(now.IsEarlierThan(expires) && !in->CanRead())
    now=wxDateTime::Now();
  if(!in->CanRead())
  {
    m_err=_T("Cannot read from socket");
    return;
  }
  
//std::cout<<".\n";
//    if(in->CanRead())
    wxString page;
    while(!in->Eof())
    {

    //if(in && url.WaitForRead(sec)); {

      in->Read(buf,buf_size);
      int nchars=in->LastRead();
//      buf[nchars]=0;
      int i;
      std::cout<<"got "<<nchars<<" chars\n";
      for(i=0;i<nchars;i++)
        page+=buf[i];
//      for(i=0;i<nchars;i++) std::cout<<buf[i];
    }
    delete in;
std::cout<<"page="<<page.mb_str()<<"\n";
std::cout<<"\n\n";
    for(i=0;i<page.Len()-6;i++)
    {
      //page.GetChar(i)
      if(page.Mid(i,3)==_T("<c>"))
      {
        m_code=page.Mid(i+3,20);
std::cout<<"code len="<<m_code.Len()<<" string="<<m_code.mb_str()<<"\n";
        m_haserr=false;
        return;
      } else if(page.Mid(i,3)==_T("<e>"))
      {
        m_err=page.Mid(i+3);
        wxString substr=_T("</e>");
//        int last=m_err.Find(_('</e>'));
        int last=m_err.Find(substr);//_('</e>'));
        m_err=m_err.Mid(0,last);
std::cout<<"err len="<<m_err.Len()<<" string="<<m_err.mb_str()<<"\n";
        return;
      }
    }
    m_err=_T("Invalid response from server");
    return;
    
  }
  else
  {
    m_err=_T("Cannot connect to server now");
  }
  return;
#if 0
//std::cout<<"page not available\n";


  //read loop expires after tot sec
  wxTimeSpan span(0,0,4,0);
  wxDateTime expires=wxDateTime::Now();
  expires+=span;
  wxDateTime now;

//std::cout<<"connected="<<\n";
  now=wxDateTime::Now();
  while(now.IsEarlierThan(expires))
  {
//std::cout<<".\n";
    if(in->CanRead())
    {
      if(in->Eof())break;
      ret+= in->GetC();
    }
    now=wxDateTime::Now();
  }
std::cout<<"got="<<ret.mb_str()<<"\n";
std::cout<<"chars arrived="<<ret.Len()<<"\n";
  delete in;
  }
 #endif 
#if 0
std::cout<<"t1\n";
  m_http=new wxHTTP();
std::cout<<"t2\n";
  wxString url=_T("http://g1ld0.is-a-geek.net");
std::cout<<"t3\n";
  wxInputStream* in=m_http->GetInputStream(url);
std::cout<<"t4\n";

  //read loop expires after tot sec
  wxTimeSpan span(0,0,40,0);
  wxDateTime expires=wxDateTime::Now();
  expires+=span;
  wxDateTime now;

  now=wxDateTime::Now();
  while(now.IsEarlierThan(expires))
  {
std::cout<<".\n";
    if(in->CanRead())
    {
      if(in->Eof())break;
      ret+= in->GetC();
    }
    now=wxDateTime::Now();
  }
std::cout<<"t5\n";
std::cout<<"got="<<ret.mb_str()<<"\n";
std::cout<<"chars arrived="<<ret.Len()<<"\n";
  delete in;
#endif
}

#if 0 
bool MyApp::OnInit()
{
  if(!wxApp::OnInit())
    return false;
  wxString title=_T("HRC");

  //Socket* sock=new Socket();
//  Socket sock; //=new Socket();
  wxString user(_("Bepi"));
  wxString key(_("123456789abc"));
  Socket sock(user,key);
  //Socket sock(wxString(_("Bepi")),wxString(_("123456789abc"))); //=new Socket();
  //Socket sock(wxString(wxT("Bepi")),wxT("123456789abc")); //=new Socket();
  std::cout<<"config done\n";

  return false; //exit
//  return true;
} 
#endif

