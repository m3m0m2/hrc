// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#if !defined DEFS_HPP
#define DEFS_HPP

#include "arch.h"

// include OpenGL
#ifdef __WXMAC__
#include "GLUT/glut.h"
#include "OpenGL/gl.h"
#include "OpenGL/glu.h"
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#endif

#include <wx/colour.h>

// for debug dump
#include <iostream>

#include <vector>

#include <wx/event.h>
#include <wx/string.h>

// for cos(), M_PI
#include <math.h>

// img_icon
#if defined OS_WINDOWS
#include "icon16.xpm"
#else
#include "icon32.xpm"
#endif

extern const wxEventType EVT_CUBE_ROTATION;
extern const wxEventType EVT_CUBE_RESTART;
extern const wxEventType EVT_CUBE_SHUFFLE;

extern const wxEventType EVT_VIEW_CLOSE;
extern const wxEventType EVT_VIEW_MOVEX;
extern const wxEventType EVT_VIEW_MOVEY;

typedef std::vector<int> int_vector;
typedef std::vector<float> float_vector;
typedef std::vector<double> double_vector;

/* defined in global.cpp */
void dump(int_vector& v);

// this need libglut for now!
void drawText(GLfloat x, GLfloat y, GLfloat z, const char* text, float scale = 0.1);

class Colors
{
  public:
    int m_n;
    GLfloat* m_data;
    Colors(int n = 0);
    void alloc(int n);
    GLfloat* getColor(int idx);
    void drawColor(int idx);
    void drawAlphaColor(int idx, float alpha);
    void dump();
    void set(int idx, wxColour& col);
    wxColour get(int idx);
    void load_default();
    void save();
    void load();
};

#include "config.hpp"

extern Colors global_colors;
extern Config* global_cfg;
extern wxString hrc_version;

#endif
