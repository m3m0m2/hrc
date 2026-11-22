// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#ifndef VIEW_HPP
#define VIEW_HPP

#include <wx/glcanvas.h>
#include <wx/wx.h>

#include "defs.hpp"
#include "hrc.hpp"

class View : public wxGLCanvas
{
    int m_pixel;
    Rotation* m_rot;
    int mouse_delta;
    int cur_x, cur_y;

  public:
    int m_n, m_l, m_dim; // n=cube dimension, l=2*side length, dim=view dimension (2,3,4)
  private:
    int m_x1, m_x2, m_x3, m_x4; // not assigned coordinates (subspace)
    float m_alpha, m_beta;      // 3D view rotation
    float m_gamma;              // 2D view rotation
    float m_translate;          // 4D mouse wheel
    bool m_cover;               // 4D open outer layer

    wxGLContext context;
    HRC& m_cube;
    int_vector m_view; // size=n, 0 means not assigned coor. + or - l means assigned coord
    int m_margin;      // canvas margins (to display text, axis)
    bool m_drawaxis;

    bool counterclockwise(int i, int j, int_vector& space); /* needed for orientation of 2d obj in n-space */

    void render2D(); // called if m_dim=2
    void render3D();
    void render4D();
    void OnEraseBackground(wxEraseEvent& event);
    void OnIdle(wxIdleEvent&);

  public:
    void SetCover(bool b);
    void set_rot(Rotation* rot);
    View(wxWindow* parent, HRC& cube, int_vector& view);
    void reset();
    void drawAxis(bool d = true);
    wxSize GetMaxSize() const; // for container layout
    wxSize GetMinSize() const;
    wxSize GetBestSize() const;
    void SetPixel(int pixel);

    void zoom(bool bigger);

    void resized(wxSizeEvent& evt);

    int getWidth();
    int getHeight();

    void render(wxPaintEvent& evt);
    void prepare3DViewport(int topleft_x, int topleft_y, int bottomrigth_x, int bottomrigth_y);
    void prepare2DViewport(int topleft_x, int topleft_y, int bottomrigth_x, int bottomrigth_y);

    // events
    void mouseMoved(wxMouseEvent& event);
    void mouseDown(wxMouseEvent& event);
    void mouseWheelMoved(wxMouseEvent& event);
    void mouseReleased(wxMouseEvent& event);
    void rightClick(wxMouseEvent& event);
    void mouseLeftWindow(wxMouseEvent& event);
    void keyPressed(wxKeyEvent& event);
    void keyReleased(wxKeyEvent& event);

    DECLARE_EVENT_TABLE()
};

#endif
