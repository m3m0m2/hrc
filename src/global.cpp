#include "defs.hpp"

//DEFINE_EVENT_TYPE(wxEVT_CUBE_ROTATION)
const wxEventType EVT_CUBE_ROTATION = wxNewEventType();
const wxEventType EVT_CUBE_RESTART = wxNewEventType();
const wxEventType EVT_CUBE_SHUFFLE = wxNewEventType();

const wxEventType EVT_VIEW_CLOSE = wxNewEventType();
const wxEventType EVT_VIEW_MOVEX = wxNewEventType();
const wxEventType EVT_VIEW_MOVEY = wxNewEventType();

void dump(int_vector& v)
{
  int i;
  std::cout<<"<";
  for(i=0;i<v.size();i++)
  {
    if(i!=0)
      std::cout<<",";
    std::cout<<v[i];
  }
  std::cout<<">";
}

///////////
//draw text string on opengl canvas
void drawText(GLfloat x,GLfloat y,GLfloat z,const char* text,float scale)
{
  const char* p;
//  float scale=0.1;
  glPushMatrix();
  glTranslatef(x,y,z);
  glScalef(scale,scale,scale);
  for(p=text;*p;p++)
    glutStrokeCharacter(GLUT_STROKE_ROMAN,*p);
  glPopMatrix();
}

//////////////////////////////////////////Colors


Colors::Colors(int n):m_data(NULL),m_n(0)
{
  if(n>0)
    alloc(n);
}
void Colors::dump()
{
  int i;
  std::cout<<"Color map:\n";
  for(i=0;i<m_n;i++)
    std::cout<<"["<<i<<"]=<"<<m_data[4*i]<<","<<m_data[4*i+1]<<","<<m_data[4*i+2]<<">\n";
}
void Colors::alloc(int n)
{
  if(m_n==n)return;  //preserve last choosed colors for next cube
  if(m_data)delete m_data;
  m_data=new GLfloat[n*4];
  m_n=n;
  //set black
  m_data[0]=m_data[1]=m_data[2]=0.0;
  m_data[3]=1.0;
//std::cout<<"a1\n";
//  load_default();
//std::cout<<"a2\n";
  load();
  //load_default();
#if 0
  int i,k;
  k=2;
  while(k*k*k<n)k++;
  GLfloat delta=1.0/(GLfloat)(k-1);
  int i1,i2,i3;
  int cnt=0;
  GLfloat* pdata=m_data;
  for(i1=0;i1<k;i1++)
    for(i2=0;i2<k;i2++)
      for(i3=0;i3<k;i3++)
      {
        if(cnt>=n)break;
        *pdata++= i1*delta;
        *pdata++= i2*delta;
        *pdata++= i3*delta;
        *pdata++= 1.0; //alpha
        cnt++;
      }
#endif
//std::cout<<"colors\n";
//dump();
}

void Colors::load_default()
{
  int n=m_n;
  int i,k;
  k=2;
  while(k*k*k<n)k++;
  GLfloat delta=1.0/(GLfloat)(k-1);
  int i1,i2,i3;
  int cnt=0;
  GLfloat* pdata=m_data;
  for(i1=0;i1<k;i1++)
    for(i2=0;i2<k;i2++)
      for(i3=0;i3<k;i3++)
      {
        if(cnt>=n)break;
        *pdata++= i1*delta;
        *pdata++= i2*delta;
        *pdata++= i3*delta;
        *pdata++= 1.0; //alpha
        cnt++;
      }
}


GLfloat* Colors::getColor(int idx)
{
//  while(idx>=m_n)idx-=m_n;
if(idx>=m_n)std::cout<<"warning color idx "<<idx<<">"<<m_n<<"\n";
  idx= idx%m_n;
  return m_data+(4*idx);
}

void Colors::drawColor(int idx)
{
  glColor4fv(getColor(idx));
}
void Colors::drawAlphaColor(int idx,float alpha)
{
  GLfloat* c=getColor(idx);
  glColor4f(c[0],c[1],c[2],(GLfloat)alpha);
}

wxColour Colors::get(int idx)
{
  GLfloat* pf=getColor(idx); 
  unsigned char col[3];
  int i;
  for(i=0;i<3;i++)
    col[i]=(unsigned char)(255.0*(*pf++));
  return wxColour(col[0],col[1],col[2]);
}
void Colors::set(int idx,wxColour& col)
{
  GLfloat* pf=getColor(idx); 
  pf[0]=col.Red()/255.0;
  pf[1]=col.Green()/255.0;
  pf[2]=col.Blue()/255.0;
  pf[3]=1.0;  //opacity
}
void Colors::save()
{
  if(global_cfg==NULL)return;
  wxConfig* cfg=global_cfg->get_cfg();
//std::cout<<"saving colors\n";
  if(cfg==NULL)
    return;
  int i;
  for(i=1;i<m_n;i++)
  {
    wxString key=wxString::Format(_T("/ColorMap/m%d/c%d"),m_n,i);
    wxColour col=get(i);
    cfg->Write(key,col.GetAsString(wxC2S_HTML_SYNTAX));
  }
  cfg->Flush();
}
void Colors::load()
{
//std::cout<<"t1\n";
  if(global_cfg==NULL)
  {
    load_default();
    return;
  }
  wxConfig* cfg=global_cfg->get_cfg();
  if(cfg==NULL)
  {
    load_default();
    return;
  }
//std::cout<<"t2\n";
//std::cout<<"loading colors\n";
  int i;
  bool succes=true;
  for(i=1;i<m_n;i++)
  {
    wxString key=wxString::Format(_T("/ColorMap/m%d/c%d"),m_n,i);
    wxString col;
    if(cfg->Read(key,&col))
    {
      wxColour c(col);
      set(i,c);
    }
    else
    {
      succes=false;break;
    }
  }
  if(!succes)
    load_default();
}



//global instance
//extern Colors global_colors();
Config* global_cfg=NULL;
Colors global_colors;

wxString hrc_version=_T("0.13");

