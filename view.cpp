

//define min()
#include <algorithm>

#include "view.hpp"



BEGIN_EVENT_TABLE(View, wxGLCanvas)
EVT_PAINT(View::render)
EVT_SIZE(View::resized)
EVT_MOTION(View::mouseMoved)
EVT_LEFT_DOWN(View::mouseDown)
EVT_LEFT_UP(View::mouseReleased)
//EVT_RIGHT_DOWN(View::rightClick)
EVT_LEAVE_WINDOW(View::mouseLeftWindow)
EVT_KEY_DOWN(View::keyPressed)
EVT_KEY_UP(View::keyReleased)
EVT_MOUSEWHEEL(View::mouseWheelMoved)
//EVT_CONTEXT_MENU(View::OnContext)
EVT_ERASE_BACKGROUND(View::OnEraseBackground)
EVT_IDLE(View::OnIdle)
END_EVENT_TABLE()


//era deltaang=5
//mouse_delta=10   ma troppo a scatti
static float deltaang=1.0;
//static float maxalpha=70.0;
static float maxalpha=90.0;

/*
void View::OnContext(wxContextMenuEvent& e)
{
std::cout<<"View::OnContext\n";
  wxMenu menu;
  wxPoint pt=e.GetPosition();
//  int id=wxFindWindowAtPoint(pt);

//  menu=new wxMenu;
  menu.Append(wxID_NEW,_("Close"));
  menu.Append(wxID_NEW,_("lbal"));

  PopupMenu(&menu,pt.x,pt.y);

}
*/

void View::OnIdle(wxIdleEvent&)
{
  Refresh();
  ::wxMilliSleep(15);
}

void View::OnEraseBackground(wxEraseEvent& event)
{
//  Refresh();
//  wxPaintEvent e;
//  render( e);
}




void View::reset()
{
  m_alpha=35;
  m_beta=35;
  m_gamma=0;  //in case 2D reset
  m_translate=0.0;  //4D
  if(m_dim==2)m_beta=0;
  Refresh();
}
// some useful events to use
void View::mouseMoved(wxMouseEvent& event)
{
////  if(m_dim<3)return; //3 and 4
  int move_x=event.GetX()-cur_x;
  int move_y=event.GetY()-cur_y;
  if(m_dim==2 && event.GetY()>(getHeight()/2))move_x=-move_x;
  bool redraw=false;
  if(!event.LeftIsDown())return;
  if(move_x>mouse_delta || move_x<-mouse_delta)
  {
    m_beta-= deltaang*move_x/mouse_delta;
    cur_x=event.GetX();
    redraw=true;
  }
  if((move_y>mouse_delta && m_alpha<maxalpha)|| (move_y<-mouse_delta && m_alpha>-maxalpha))
  {
    m_alpha+= deltaang*move_y/mouse_delta;
    cur_y=event.GetY();
    redraw=true;
  }
  if(m_beta>360)m_beta-=360;
  if(m_beta<0)m_beta+=360;
  if(m_alpha>maxalpha)m_alpha=maxalpha;
  if(m_alpha<-maxalpha)m_alpha=-maxalpha;
  if(redraw)Refresh();
}
void View::mouseDown(wxMouseEvent& event)
{
SetFocus();
SetFocusFromKbd();
  cur_x=event.GetX();
  cur_y=event.GetY();
//  std::cout<<"mouse left down\n";
  SetFocus();

  if(m_dim==2)
  {
//    std::cout <<"cur_x="<<cur_x<<" cur_y="<<cur_y<<"\n";
    int width,height;
    GetSize(&width,&height);
//    std::cout <<"width="<<width<<" height="<<height<<"\n";
    if(cur_x<width/2)m_gamma-=90;
    else m_gamma+=90;
    if(m_gamma>360)m_gamma-=360;
    if(m_gamma<0)m_gamma+=360;
    Refresh();
  }

}
void View::mouseWheelMoved(wxMouseEvent& event)
{
//  int min_translate=(int)(-getWidth()*12);
//  int max_translate=(int)(getWidth()*6.5);
  int min_translate=(int)(-m_pixel*12);
  int max_translate=(int)(m_pixel*11);


  if(m_translate>(max_translate-3*m_pixel))
    m_translate+=event.GetWheelRotation()*m_pixel/300;
  else
    m_translate+=event.GetWheelRotation()*m_pixel/100;
  if(m_translate<min_translate)m_translate=min_translate;
  if(m_translate>max_translate)m_translate=max_translate;
  Refresh();
}
void View::mouseReleased(wxMouseEvent& event) {}
void View::rightClick(wxMouseEvent& event) {}
void View::mouseLeftWindow(wxMouseEvent& event) {}
void View::keyPressed(wxKeyEvent& event)
{
  int c=event.GetKeyCode();
//  std::cout<<"pressed key "<<c<<"\n";
  int delta=deltaang*3;

  if(c==WXK_LEFT)
  {
//    std::cout<<"left\n";
    m_beta+=delta;
  }
  else if(c==WXK_RIGHT)
  {
//    std::cout<<"right\n";
    m_beta-=delta;
  }
  else if(c==WXK_UP)
  {
//    std::cout<<"up\n";
//    if(m_alpha>-maxalpha)
    m_alpha-=delta;
  }
  else if(c==WXK_DOWN)
  {
//    std::cout<<"down\n";
      m_alpha+=delta;
  }
  else if(c==WXK_PAGEUP)
  {
      m_translate+=(int)((float)m_pixel*0.4);
  }
  else if(c==WXK_PAGEDOWN)
  {
      m_translate-=(int)((float)m_pixel*0.4);
  }
  else
  {
//     event.Skip();
     return;
  }
  if(m_beta>360)m_beta-=360;
  if(m_beta<0)m_beta+=360;
  if(m_alpha>maxalpha)m_alpha=maxalpha;
  if(m_alpha<-maxalpha)m_alpha=-maxalpha;

  int min_translate=(int)(-m_pixel*12);
  int max_translate=(int)(m_pixel*11);
  if(m_translate<min_translate)m_translate=min_translate;
  if(m_translate>max_translate)m_translate=max_translate;

  Refresh();
}
void View::keyReleased(wxKeyEvent& event) {}



void View::set_rot(Rotation* rot)
{
  m_rot=rot;
}







//int gl_flags[] = {WX_GL_RGBA, WX_GL_DOUBLEBUFFER, WX_GL_DEPTH_SIZE, 16, 0};
//int gl_flags[] = {WX_GL_RGBA, WX_GL_DOUBLEBUFFER, WX_GL_DEPTH_SIZE, 16, WX_GL_MIN_RED,8,WX_GL_MIN_GREEN,8,WX_GL_MIN_BLUE,8,WX_GL_MIN_ALPHA,8,0};
//int gl_flags[] = {WX_GL_RGBA, WX_GL_DOUBLEBUFFER, WX_GL_DEPTH_SIZE, 16, WX_GL_MIN_RED,8,WX_GL_MIN_GREEN,8,WX_GL_MIN_BLUE,8,WX_GL_MIN_ALPHA,8, WX_GL_MIN_ACCUM_RED,8,WX_GL_MIN_ACCUM_GREEN,8,WX_GL_MIN_ACCUM_BLUE,8,WX_GL_MIN_ACCUM_ALPHA,8,0};
int gl_flags[] = {WX_GL_RGBA, WX_GL_DOUBLEBUFFER, WX_GL_DEPTH_SIZE, 16,
WX_GL_MIN_RED,8,WX_GL_MIN_GREEN,8,WX_GL_MIN_BLUE,8,WX_GL_MIN_ALPHA,8, 0};
//WX_GL_MIN_ACCUM_RED,4,WX_GL_MIN_ACCUM_GREEN,4,WX_GL_MIN_ACCUM_BLUE,4,0};

View::View(wxWindow* parent,HRC& cube,int_vector& view)
  :wxGLCanvas(parent, wxID_ANY,  wxDefaultPosition, wxDefaultSize, 0, wxT("GLCanvas"), gl_flags),
   m_cube(cube),m_view()
{
  int i;

  m_pixel=300;

  m_gamma=0.0;
  mouse_delta=2;
  m_drawaxis=false;
  m_n=cube.m_n;
  m_l=cube.m_l;
  m_alpha=m_beta=0.0;
  m_translate=0.0;
  m_cover=false;

  m_margin=10;

  m_view.reserve(view.size());
//printf("view.size=%d\n",view.size());
  m_view.assign(view.begin(),view.end());

  m_dim=0;
  m_x1=m_x2=m_x3=m_x4=-1;
  for(i=0;i<view.size();i++)
  {
    if(view[i]==0)
    {
      m_dim++;
      if(m_x1<0)m_x1=i;
      else if(m_x2<0)m_x2=i;
      else if(m_x3<0)m_x3=i;
      else if(m_x4<0)m_x4=i;
      else assert(0);  //if m_dim>4
    }
  }
  assert(m_dim>=2 && m_dim<=4);

  //swap coordinate if 2D surfaces have not counterclockwise orientation


  int k;
  for(k=0;k<4;k++)
  {
  if(!counterclockwise(m_x1,m_x2,view))
  {
    int tmp=m_x1;
    m_x1=m_x2;m_x2=tmp;
  }
  if(m_dim>2 && !counterclockwise(m_x2,m_x3,view))
  {
    int tmp=m_x2;
    m_x2=m_x3;m_x3=tmp;
  }
  if(m_dim>3 && !counterclockwise(m_x3,m_x4,view))
  {
    int tmp=m_x3;
    m_x3=m_x4;m_x4=tmp;
  }
  }



}
wxSize View::GetMaxSize() const
{
//  return wxSize(800,800);
//  return wxSize(2*m_pixel,2*m_pixel);
  return wxSize(m_pixel+3,m_pixel+3);
}
wxSize View::GetMinSize() const
{
//  return wxSize(m_pixel,m_pixel);
  return wxSize(m_pixel-3,m_pixel-3);
}
wxSize View::GetBestSize() const
{
//  return wxSize(300,300);
  return wxSize(m_pixel,m_pixel);
}
void View::SetPixel(int pixel)
{
  m_pixel=pixel;
}




void View::zoom(bool bigger)
{
  int max_pixel=1000;
  int min_pixel=150;
  if(bigger)
    m_pixel+= m_pixel/10;
  else
    m_pixel-= m_pixel/10;
  if(m_pixel>max_pixel)m_pixel=max_pixel;
  if(m_pixel<min_pixel)m_pixel=min_pixel;
  Layout();
  SetCurrent();
  Refresh();
//  Refresh(false);
//  this->Refresh();
//  Update();
}


void View::resized(wxSizeEvent& evt)
{
    wxGLCanvas::OnSize(evt);
    Layout();
///    Refresh();
}

void View::prepare3DViewport(int topleft_x, int topleft_y, int bottomrigth_x, int bottomrigth_y)
{
    /*
     *  Inits the OpenGL viewport for drawing in 3D.
     */
  glDisable(GL_CULL_FACE);
//    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black Background
//    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // White Background
//    glClearDepth(1.0f);	// Depth Buffer Setup
    glEnable(GL_DEPTH_TEST); // Enables Depth Testing
    glDepthFunc(GL_LEQUAL); // The Type Of Depth Testing To Do
    //        glDepthFunc(GL_ALWAYS); // The Type Of Depth Testing To Do
    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    //glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    //    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    glEnable(GL_COLOR_MATERIAL);

//    glViewport(topleft_x, topleft_y, bottomrigth_x-topleft_x, bottomrigth_y-topleft_y);
    glViewport(0, 0, bottomrigth_x-topleft_x, bottomrigth_y-topleft_y);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float ratio_w_h = (float)(bottomrigth_x-topleft_x)/(float)(bottomrigth_y-topleft_y);
//    gluPerspective(45 /*view angle*/, ratio_w_h, 0.1 /*clip close*/, 200 /*clip far*/);
//FIX
//    gluPerspective(45 /*view angle*/, ratio_w_h, 0.1 /*clip close*/, 10000 /*clip far*/);
    gluPerspective(25 /*view angle*/, ratio_w_h, 0.1 /*clip close*/, 10000 /*clip far*/);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
 // glPointSize(2.0);
   glLineWidth(1.8);
}

void View::drawAxis(bool d)
{
  m_drawaxis=d;
  m_margin= d?20:10;
  Refresh();// Update();
}
void View::prepare2DViewport(int topleft_x, int topleft_y, int bottomrigth_x, int bottomrigth_y)
{

    /*
     *  Inits the OpenGL viewport for drawing in 2D
     */

//    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black Background
    glEnable(GL_TEXTURE_2D);   // textures
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    glViewport(topleft_x, topleft_y, bottomrigth_x-topleft_x, bottomrigth_y-topleft_y);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
glRotatef( 180.0, 1, 0, 0 );
glRotatef( m_gamma, 0, 0, 1 );

    gluOrtho2D(topleft_x, bottomrigth_x, bottomrigth_y, topleft_y);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int View::getWidth()
{
//    return GetSize().x;
    return m_pixel;
}

int View::getHeight()
{
//    return GetSize().y;
    return m_pixel;
}





void View::render( wxPaintEvent& evt )
{
    if(!IsShown()) return;

    //wxGLCanvas::SetCurrent();
    SetCurrent();

    wxPaintDC(this); // only to be used in paint events. use wxClientDC to paint outside the paint event

//TODO: clear with white color
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f); // White Background
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

//std::cout<<"render: m_dim="<<m_dim<<"\n";
  if(m_dim==2)
    render2D();
  else if(m_dim==3)
    render3D();
  else if(m_dim==4)
    render4D();

//  glFlush();
  SwapBuffers();
  glFinish(); //mm hahah
}


/* I don't calc determinant of matrix with vectors:
 b_i,b_j, b_k!=i,j that for orthonormal base is 1 or -1
*/
bool View::counterclockwise(int i,int j,int_vector& space)
{
  int k;
  bool ret=true;
  if(((i+j)&1)==0)ret=false; // even sum, ex. i=0, j=2
  for(k=0;k<space.size();k++)
  {
    if(k==i || k==j || space[k]==0)continue;
    if(space[k]<0) ret=!ret;
  }
  if(i>j) ret=!ret;
  return ret;
}









void View::render2D()
{

    // ------------- draw some 3D ----------------
    prepare3DViewport(-getWidth()/2,-getHeight()/2,getWidth()/2, getHeight()/2);
    glLoadIdentity();
    glEnable (GL_BLEND);
    glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glTranslatef(0,0,-1.85*getWidth());

    glTranslatef(0,0,-1.5*getWidth());

//    glRotatef(m_alpha,1,0,0);
//    glRotatef(-m_beta,0,1,0);
    glRotatef(m_beta,0,0,1);

    int i1,i2,i3,space,w;
//    int ksgn,kidx;
    space=std::min(getHeight(),getWidth())-2*m_margin;
    w=space/(2*m_l);  //different from 2D
    int color_idx;
   int i;
   int_vector facelet;
   int_vector pos_orig;
   for(i=0;i<m_n;i++)
   {
     facelet.push_back(m_view[i]);
     pos_orig.push_back(m_view[i]);
   }

   int coord[3];
   int j1,j2;
   GLfloat pts[4][3];
   GLfloat* pfl;

   int rot_dir=-1;
   GLfloat rot_axis[3]={0.0,0.0,0.0};
   int orient=0;

   int outer_axis=0;  //0 if rotation on plane, 1 if 1 axis outside, 2: 2dim space -> another 2dim
   outer_axis=2;
   if(m_x1==m_rot->m_xfrom || m_x1==m_rot->m_xto)outer_axis--;
   if(m_x2==m_rot->m_xfrom || m_x2==m_rot->m_xto)outer_axis--;

//std::cout<<"m_x1="<<m_x1<<" m_x2="<<m_x2<<" xfrom="<<m_rot->m_xfrom<<" xto="<<m_rot->m_xto<<" outer_axis="<<outer_axis<<"\n";
   if(outer_axis==0)
   {
     rot_dir=2;
     orient=-1;
     if(m_x1==m_rot->m_xfrom)
       orient=1;
   }else if(outer_axis==1)
   {
     if(m_x1==m_rot->m_xfrom || m_x1==m_rot->m_xto)rot_dir=1;
     else rot_dir=0;
     orient=-1;
     if(m_x1==m_rot->m_xto || m_x2==m_rot->m_xfrom)
       orient=1;
//fix orient
   }else
   {
     rot_dir=0;
     orient=-1;
     if(m_rot->m_xfrom>m_rot->m_xto)orient=1;
//fix orient
   }
    rot_axis[rot_dir]=orient;

//rot_axis[1]=1.0;


//std::cout<<"m_x1="<<m_x1<<" m_x2="<<m_x2<<"\n";

    for(i1=0;i1<m_l;i1++)
      for(i2=0;i2<m_l;i2++)
      {
//        for(i=0;i<m_n;i++) facelet[i]=m_view[i];
        facelet[m_x1]=-m_l+1+2*i1;
        facelet[m_x2]=-m_l+1+2*i2;
//dump(facelet);
        bool is_rotating=m_rot->is_facelet_rotating(facelet);
if(is_rotating && 0)
{
  std::cout<<"i1="<<i1<<" i2="<<i2<<"\n";
  std::cout<<"is_rotating="<<is_rotating<<"\n";
}
//std::cout<<"i1="<<i1<<" i2="<<i2<<"\n";
        color_idx=m_cube.col_idx(facelet);
        global_colors.drawColor(color_idx);
//std::cout<<"test1\n";

        coord[0]= facelet[m_x1]-1;
        coord[1]= facelet[m_x2]-1;
        coord[2]=m_l;
        for(j1=0;j1<4;j1++)
        {
//std::cout<<"  j1="<<j1<<"\n";
          pfl=pts[j1];
          for(j2=0;j2<3;j2++)
            pfl[j2]=coord[j2]*w;
           ///m_rot->rotate_point(pos_orig,pos_new);
          if(j1==0)coord[0]+=2;
          else if(j1==1)coord[1]+=2;
          else if(j1==2)coord[0]-=2;
        }

        glPushMatrix();
        if(is_rotating)
          glRotatef(m_rot->m_angle,rot_axis[0],rot_axis[1],rot_axis[2]);

        glBegin(GL_QUADS);
        for(j1=0;j1<4;j1++)
          glVertex3fv(pts[j1]);
        glEnd();
        // border
        global_colors.drawColor(0);  //black
        glBegin(GL_LINE_LOOP);
        for(j1=0;j1<4;j1++)
          glVertex3fv(pts[j1]);
        glEnd();

        if(is_rotating && outer_axis!=0)
        {
          for(j1=0;j1<m_n;j1++)
            pos_orig[j1]=facelet[j1];
          m_rot->rotate_facelet_from(pos_orig);  //take facelet color from previous one that will go here
          glRotatef(-90,rot_axis[0],rot_axis[1],rot_axis[2]);
          color_idx=m_cube.col_idx(pos_orig);
          global_colors.drawColor(color_idx);

        glBegin(GL_QUADS);
        for(j1=0;j1<4;j1++)
          glVertex3fv(pts[j1]);
        glEnd();
        // border
        global_colors.drawColor(0);  //black
        glBegin(GL_LINE_LOOP);
        for(j1=0;j1<4;j1++)
          glVertex3fv(pts[j1]);
        glEnd();

        }
        glPopMatrix();

//std::cout<<"facelet("<<i1<<","<<i2<<")="<<color_idx<<" pos_idx="<<m_cube.pos_idx(m_view)<<"\n";
      }
    // border

  if(m_drawaxis)
  {
      //float axislen=w*1.0*m_l*1.00;
      float axislen=w*1.0*m_l*1.2;
      //float arrowlen=axislen/12.0;
      float arrowlen=axislen/6.0;

      glBegin(GL_LINES);
      glVertex3f(axislen-arrowlen/2, 0, 0);  //center
      glVertex3f(axislen+arrowlen, 0, 0);  //x1
      glVertex3f(0,axislen-arrowlen/2, 0);  //center
      glVertex3f(0,axislen+arrowlen, 0);  //x2
      glEnd();
      glBegin(GL_TRIANGLES);
      glVertex3f(axislen+arrowlen, -arrowlen/2, 0);
      glVertex3f(axislen+arrowlen*2, 0, 0);
      glVertex3f(axislen+arrowlen, arrowlen/2, 0);
      glVertex3f(-arrowlen/2,axislen+arrowlen,0);
      glVertex3f(0,axislen+arrowlen*2,0);
      glVertex3f(arrowlen/2,axislen+arrowlen,0);
      glEnd();
      drawText(axislen+arrowlen,arrowlen/2,0,wxString::Format(_T("x%d"),m_x1+1).ToAscii(),0.2);
      drawText(arrowlen/2,axislen+arrowlen,0,wxString::Format(_T("x%d"),m_x2+1).ToAscii(),0.2);
  }

}


///////////////////////////////
void View::render3D()
{

    // ------------- draw some 3D ----------------
    prepare3DViewport(-getWidth()/2,-getHeight()/2,getWidth()/2, getHeight()/2);
    glLoadIdentity();
    glEnable (GL_BLEND);
    glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glTranslatef(0,0,-1.85*getWidth());
        glTranslatef(0,0,-1.5*getWidth());
        glTranslatef(0,0,m_translate/3);
    glRotatef(m_alpha,1,0,0);
    glRotatef(-m_beta,0,1,0);

    int i1,i2,i3,space,w;
    int ksgn,kidx,k1,k2;
    space=std::min(getHeight(),getWidth())-2*m_margin;
    w=space/(2*m_l);  //different from 2D
    int color_idx;
   int i;
   int_vector facelet;
   float_vector pos_orig;
   float_vector pos_new;
   for(i=0;i<m_n;i++)
   {
     facelet.push_back(m_view[i]);
     pos_orig.push_back((float)m_view[i]);
     pos_new.push_back(0.0);
   }

   int coord[3];
   int j1,j2;
   GLfloat pts[4][3];
   GLfloat* pfl;

    for(ksgn=-1;ksgn<2;ksgn+=2) //sign (back/front)
      for(kidx=0;kidx<3;kidx++) //index of assigned coord (-m_l or m_l)
      {
        k1=(kidx==0)?1:0;
        k2=(kidx==2)?1:2;
        for(i1=0;i1<m_l;i1++)
        {
          for(i2=0;i2<m_l;i2++)
          {
            coord[kidx]=m_l*ksgn;
            coord[k1]=-m_l+1+2*i1;
            coord[k2]=-m_l+1+2*i2;

            for(i=0;i<m_n;i++)  //becouse previous rotate_facelet_from() changes
              facelet[i]=m_view[i];
            facelet[m_x1]=coord[0];
            facelet[m_x2]=coord[1];
            facelet[m_x3]=coord[2];
            bool is_rotating=m_rot->is_facelet_rotating(facelet);
            bool is_visible=m_rot->is_facelet_visible_on_rotation(facelet,m_view);

//            color_idx=m_cube.col_idx(m_view);
            color_idx=m_cube.col_idx(facelet);
            global_colors.drawColor(color_idx);
            if(!is_visible && is_rotating)  //alpha color up to 45degrees same color_idx, then changet
            {
//if(kidx==3 && coord[kidx]==-m_l)
//  std::cout<<"facelet <"<<coord[0]<<","<<coord[1]<<","<<coord[2]<<">\n";
              float alpha;
              if(m_rot->m_angle>45)
              {
                m_rot->rotate_facelet_from(facelet);  //take facelet color from previous one that will go here
                alpha=(m_rot->m_angle-45)/45.0;
              }else
              {
                alpha=(45-m_rot->m_angle)/45.0;
              }
              color_idx=m_cube.col_idx(facelet);
              global_colors.drawAlphaColor(color_idx,alpha);
            }

            coord[k1]+= -1;
            coord[k2]+= -1;
            for(j1=0;j1<4;j1++)
            {
              pfl=pts[j1];
              for(j2=0;j2<3;j2++)
                pfl[j2]=coord[j2]*w;
              if(is_rotating && is_visible)
              {
                pos_orig[m_x1]=pfl[0];
                pos_orig[m_x2]=pfl[1];
                pos_orig[m_x3]=pfl[2];
                //if always visible, outside subspace nothing should rotate and change
                m_rot->rotate_point(pos_orig,pos_new);
                pfl[0]=pos_new[m_x1];
                pfl[1]=pos_new[m_x2];
                pfl[2]=pos_new[m_x3];
              }

              if(j1==0)coord[k1]+=2;
              else if(j1==1)coord[k2]+=2;
              else if(j1==2)coord[k1]-=2;
            }

            glBegin(GL_QUADS);
            for(j1=0;j1<4;j1++)
              glVertex3fv(pts[j1]);
            glEnd();
            // border
            global_colors.drawColor(0);  //black
            glBegin(GL_LINE_LOOP);
            for(j1=0;j1<4;j1++)
              glVertex3fv(pts[j1]);
            glEnd();
          }
        }
//std::cout<<"facelet("<<i1<<","<<i2<<")="<<color_idx<<" pos_idx="<<m_cube.pos_idx(m_view)<<"\n";
      }
    if(m_drawaxis)
    {
      float axislen=w*1.0*m_l*1.00*1.2;
      //float arrowlen=axislen/12.0;
      float arrowlen=axislen/6.0;

      glBegin(GL_LINES);
      glVertex3f(axislen-arrowlen/2, 0, 0);  //center
      glVertex3f(axislen+arrowlen, 0, 0);  //x1
      glVertex3f(0,axislen-arrowlen/2, 0);  //center
      glVertex3f(0,axislen+arrowlen, 0);  //x2
      glVertex3f(0,0,axislen-arrowlen/2);  //center
      glVertex3f(0,0,axislen+arrowlen);  //x3
      glEnd();
      glBegin(GL_TRIANGLES);
      glVertex3f(axislen+arrowlen, -arrowlen/2, 0);
      glVertex3f(axislen+arrowlen*2, 0, 0);
      glVertex3f(axislen+arrowlen, arrowlen/2, 0);
      glVertex3f(-arrowlen/2,axislen+arrowlen,0);
      glVertex3f(0,axislen+arrowlen*2,0);
      glVertex3f(arrowlen/2,axislen+arrowlen,0);
      glVertex3f(0,-arrowlen/2,axislen+arrowlen);
      glVertex3f(0,0,axislen+arrowlen*2);
      glVertex3f(0,arrowlen/2,axislen+arrowlen);
      glEnd();
      drawText(axislen+arrowlen,arrowlen/2,0,wxString::Format(_T("x%d"),m_x1+1).ToAscii(),0.2);
      drawText(arrowlen/2,axislen+arrowlen,0,wxString::Format(_T("x%d"),m_x2+1).ToAscii(),0.2);
      drawText(arrowlen/2,0,axislen+arrowlen,wxString::Format(_T("x%d"),m_x3+1).ToAscii(),0.2);
  }
}


void View::SetCover(bool b)
{
  m_cover=b;
  Refresh();
}

void View::render4D()
{

    // ------------- draw some 3D ----------------
    prepare3DViewport(-getWidth()/2,-getHeight()/2,getWidth()/2, getHeight()/2);
    glLoadIdentity();
    glEnable (GL_BLEND);
    glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//    glDisable(GL_CULL_FACE);
//    glShadeModel(GL_SMOOTH);

    glTranslatef(0,0,-5.5*getWidth());
        glTranslatef(0,0,-4.3*getWidth());
    glTranslatef(0,0,m_translate);
    glRotatef(m_alpha,1,0,0);
    glRotatef(-m_beta,0,1,0);

    int i1,i2,i3,space,w;
    int sgn1,sgn2,idx1,idx2,k1,k2;
    space=std::min(getHeight(),getWidth())-2*m_margin;
    w=space/(2*m_l);  //different from 2D
    int color_idx;

   int i,j1,j2;
   int_vector facelet;
   float_vector pos_orig;
   float_vector pos_new;
//std::cout<<"test0\n";
//std::cout<<"m_n="<<m_n<<" m_view.size="<<m_view.size()<<"\n";
   for(i=0;i<m_n;i++)
   {
     facelet.push_back(m_view[i]);
//std::cout<<"m_view["<<i<<"]="<<m_view[i]<<"\n";
     pos_orig.push_back((float)m_view[i]);
     pos_new.push_back(0.0);
     //     pos.push_back((float)m_view[i]);
   }

   int coord[4];
   GLdouble v4[3]; //normal vector for 4-th dimension
   GLdouble newpt[4];

   GLdouble pts[4][3];
   GLdouble* pfl;

    for(sgn1=-1;sgn1<2;sgn1+=2) //sign (back/front)
      for(idx1=1;idx1<4;idx1++) //index of assigned coord (-m_l or m_l)
//      for(idx1=0;idx1<3;idx1++) //index of assigned coord (-m_l or m_l)
        for(sgn2=-1;sgn2<2;sgn2+=2) //sign (back/front)
          for(idx2=0;idx2<idx1;idx2++) //index of assigned coord (-m_l or m_l)
//          for(idx2=(idx1+1);idx2<4;idx2++) //index of assigned coord (-m_l or m_l)
          {
            k1=0;
            if(k1==idx1||k1==idx2)k1++;
            if(k1==idx1||k1==idx2)k1++;
            k2=k1+1;
            if(k2==idx1||k2==idx2)k2++;
            if(k2==idx1||k2==idx2)k2++;

            for(i1=0;i1<m_l;i1++)
              for(i2=0;i2<m_l;i2++)
              {
                coord[idx1]=m_l*sgn1;
                coord[idx2]=m_l*sgn2;
                coord[k1]=-m_l+1+2*i1;
                coord[k2]=-m_l+1+2*i2;

                for(i=0;i<m_n;i++)
                  pos_orig[i]=facelet[i]=m_view[i];

                facelet[m_x1]=coord[0];
                facelet[m_x2]=coord[1];
                facelet[m_x3]=coord[2];
                facelet[m_x4]=coord[3];
//std::cout<<"facelet["<<m_x1<<"]="<<facelet[m_x1]<<"\n";
//std::cout<<"facelet["<<m_x2<<"]="<<facelet[m_x2]<<"\n";
//std::cout<<"facelet["<<m_x3<<"]="<<facelet[m_x3]<<"\n";
//std::cout<<"facelet["<<m_x4<<"]="<<facelet[m_x4]<<"\n";

                bool is_rotating=m_rot->is_facelet_rotating(facelet);
                bool is_visible=m_rot->is_facelet_visible_on_rotation(facelet,m_view);

//                float alpha=0.5;
//                if(!m_cover)alpha=1.0;
                float alpha=1.0;
                if(coord[3]==m_l)alpha=0.7;

//std::cout<<"test1\n";
                if(is_visible)
                  color_idx=m_cube.col_idx(facelet);
//std::cout<<"test2\n";
//                global_colors.drawColor(color_idx);
//                global_colors.drawAlphaColor(color_idx,alpha);
                if(is_rotating && !is_visible)  //alpha color up to 45degrees same color_idx, then changet
                {
//std::cout<<"test3\n";
                  if(m_rot->m_angle>45)
                  {
                    m_rot->rotate_facelet_from(facelet);  //take facelet color from previous one that will go here
                    alpha=alpha*(m_rot->m_angle-45)/45.0;
                  }else
                  {
                    alpha=alpha*(45-m_rot->m_angle)/45.0;
                  }
                  color_idx=m_cube.col_idx(facelet);
                  //change less alpha
                }
//std::cout<<"coord=<"<<coord[0]<<","<<coord[1]<<","<<coord[2]<<","<<coord[3]<<">";
//std::cout<<" alpha="<<alpha<<" angle="<<m_rot->m_angle<<"\n";
                global_colors.drawAlphaColor(color_idx,alpha);
                coord[k1]+= -1;
                coord[k2]+= -1;
                for(j1=0;j1<4;j1++)
                {
                  v4[0]=coord[0];
                  v4[1]=coord[1];
                  v4[2]=coord[2];


                  pfl=pts[j1];
                  for(j2=0;j2<4;j2++)
                    newpt[j2]=coord[j2];

                  if(is_rotating && is_visible)
                  {
                    pos_orig[m_x1]=coord[0];
                    pos_orig[m_x2]=coord[1];
                    pos_orig[m_x3]=coord[2];
                    pos_orig[m_x4]=coord[3];
                    //if always visible, outside subspace nothing should rotate and change
                    m_rot->rotate_point(pos_orig,pos_new);
                    newpt[0]=pos_new[m_x1];
                    newpt[1]=pos_new[m_x2];
                    newpt[2]=pos_new[m_x3];
                    newpt[3]=pos_new[m_x4];
                  }
                  float width=1.0;
                  for(j2=0;j2<3;j2++)
                    pfl[j2]=newpt[j2]*(1.0+width*(m_l+newpt[3])/m_l)*w;
		  //  pfl[j2]=(newpt[j2]+width*(m_l+newpt[3])*v4[j2]/m_l)*w;

                  if(j1==0)coord[k1]+=2;
                  else if(j1==1)coord[k2]+=2;
                  else if(j1==2)coord[k1]-=2;
                }

if(m_cover || (idx1!=3 || coord[3]!=m_l))
{
                glBegin(GL_QUADS);
                for(j1=0;j1<4;j1++)
                  glVertex3dv(pts[j1]);
                glEnd();
                // border
                global_colors.drawColor(0);  //black
                glBegin(GL_LINE_LOOP);
                for(j1=0;j1<4;j1++)
                  glVertex3dv(pts[j1]);
                glEnd();
}
              }
          }

    if(m_drawaxis)
    {
      //float axislen=getWidth()*1.2;
      //float arrowlen=m_margin*2;
      //float axislen=w*2.0*m_l*1.45;
      float axislen=w*2.0*m_l*1.45*1.2;
      float arrowlen=axislen/12.0;//m_margin*2;

      global_colors.drawColor(0);  //black
      glBegin(GL_LINES);
      glVertex3f(axislen-arrowlen, 0, 0);  //center
      glVertex3f(axislen+2*arrowlen, 0, 0);  //x1
      glVertex3f(0,axislen-arrowlen, 0);  //center
      glVertex3f(0,axislen+2*arrowlen, 0);  //x2
      glVertex3f(0,0,axislen-arrowlen);  //center
      glVertex3f(0,0,axislen+2*arrowlen);  //x3
      glVertex3f(axislen-1.5*arrowlen,axislen-1.5*arrowlen,axislen-1.5*arrowlen);  //center
      //glVertex3f(axislen+2*arrowlen,axislen+2*arrowlen,axislen+2*arrowlen);  //x4
      glVertex3f(axislen+0.3*arrowlen,axislen+0.3*arrowlen,axislen+0.3*arrowlen);  //x4
      glEnd();
      glBegin(GL_TRIANGLES);
      glVertex3f(axislen+2*arrowlen, -arrowlen, 0);
      glVertex3f(axislen+4*arrowlen, 0, 0);
      glVertex3f(axislen+2*arrowlen, arrowlen, 0);
      glVertex3f(-arrowlen,axislen+2*arrowlen,0);
      glVertex3f(0,axislen+4*arrowlen,0);
      glVertex3f(arrowlen,axislen+2*arrowlen,0);
      glVertex3f(0,-arrowlen,axislen+2*arrowlen);
      glVertex3f(0,0,axislen+4*arrowlen);
      glVertex3f(0,arrowlen,axislen+2*arrowlen);

//      glVertex3f(axislen+1.5*arrowlen,axislen+0.5*arrowlen,axislen+1.5*arrowlen);
//      glVertex3f(axislen+2*arrowlen,axislen+2*arrowlen,axislen+2*arrowlen);
//      glVertex3f(axislen+0.5*arrowlen,axislen+1.5*arrowlen,axislen+1.5*arrowlen);

      glVertex3f(axislen-0.2*arrowlen,axislen-1.2*arrowlen,axislen-0.2*arrowlen);
      glVertex3f(axislen+0.3*arrowlen,axislen+0.3*arrowlen,axislen+0.3*arrowlen);
      glVertex3f(axislen-1.2*arrowlen,axislen-0.2*arrowlen,axislen-0.2*arrowlen);
      glEnd();
      drawText(axislen+2*arrowlen,arrowlen,0,wxString::Format(_T("x%d"),m_x1+1).ToAscii(),0.6);
      drawText(arrowlen,axislen+2*arrowlen,0,wxString::Format(_T("x%d"),m_x2+1).ToAscii(),0.6);
      drawText(arrowlen,0,axislen+2*arrowlen,wxString::Format(_T("x%d"),m_x3+1).ToAscii(),0.6);
//      drawText(axislen+2*arrowlen,axislen+0*arrowlen,axislen+2*arrowlen,wxString::Format(_T("x%d"),m_x4+1).ToAscii(),0.6);
      drawText(axislen-3.5*arrowlen,axislen-1.0*arrowlen,axislen+0.0*arrowlen,wxString::Format(_T("x%d"),m_x4+1).ToAscii(),0.6);
  }
}




