#if !defined SOCKET_HPP
#define SOCKET_HPP


#include <wx/stream.h>
#include <wx/protocol/http.h>
#include <wx/string.h>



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

