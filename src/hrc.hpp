// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

/* Hyper Rubik Cube */
#if !defined HRC_HPP
#define HRC_HPP

#include "defs.hpp"

typedef struct
{
    int color;
    int flag;
} facelet_t;

/* Used to pass data from row_widget to views container with an event */
class Rotation
{
  public:
    int m_xfrom, m_xto;
    int_vector& m_cut;
    int_vector& m_dir;
    float m_angle;
    Rotation(int ip, int iq, int_vector& cut, int_vector& dir);
    void dump();
    bool is_plane_rotating(int_vector& view); // a plane is rotating on his plane?
    bool is_facelet_in_space(int_vector& facelet, int_vector& subspace);
    void rotate_facelet(int_vector& facelet, float_vector& position);               // position is float new coord
    bool is_facelet_visible_on_rotation(int_vector& facelet, int_vector& subspace); // visible during rotation?
    bool is_facelet_rotating(int_vector& view);
    void rotate_point(float_vector& orig_pos, float_vector& new_pos); // position is float new coord
    void rotate_facelet_from(int_vector& facelet);                    // facelet changes to which facelet will go here

    // call after construct
    void random(int n, int l);
};

class HRC
{
    facelet_t* facelet;
    int m_max;

  public:
    int m_n; // dimensions
    int m_l; // num of cuts, nxn facelets for face
    HRC(int n = 3, int l = 3);
    ~HRC();
    // facelet position
    int col_idx(int_vector& dv); // return color
    int pos_idx(int_vector& dv);
    int max_pos_idx();
    int_vector& pos_vect(int idx);
    void rotate(int ip, int iq, int_vector& cut, int_vector& dir);
    void rotate(Rotation* rot);
    bool flet_in_space(int_vector& f, int ip, int iq, int_vector& cut, int_vector& dir);
    bool flet_in_space(int idx, int ip, int iq, int_vector& cut, int_vector& dir);
    int_vector& rot_flet(int_vector& f, int ip, int iq);
    void init_colors();
    void dump();
    // for serialization
    int get_color(int idx);
    void set_color(int idx, int color);

    void out(std::ostream& o);
    static HRC* in(std::istream& i);
    // info
    int info_fac_on_vertex();
    int info_edges_on_vertex();
    int info_facelets();
    int info_2Dboundaries();
    int info_vertexes();
    int info_fac_on_edge();
    int info_3Dregions();
};

#endif
