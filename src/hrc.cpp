// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

/* Hyper Rubik Cube */
#include <assert.h>
#include <cstdlib> //for std::rand
#include <ctime>
#include <stdio.h>

#include "defs.hpp"
#include "hrc.hpp"

void Rotation::random(int n, int l)
{
    int i;
    static bool init = true;
    if (init)
    {
        std::srand((unsigned)std::time(0));
        init = false;
    }
    m_xfrom = rand() % n;
    m_xto = rand() % (n - 1);
    if (m_xto >= m_xfrom)
        m_xto++;
    m_angle = 0.0;
    for (i = 0; i < m_cut.size(); i++)
    {
        m_cut[i] = (rand() % (l + 1)) * 2 - l;
        m_dir[i] = rand() % 2;
        if (m_cut[i] == l)
            m_dir[i] = 0;
        if (m_cut[i] == -l)
            m_dir[i] = 1;
    }
}

Rotation::Rotation(int ip, int iq, int_vector& cut, int_vector& dir) : m_xfrom(ip), m_xto(iq), m_cut(cut), m_dir(dir), m_angle(0.0)
{
}

bool Rotation::is_facelet_in_space(int_vector& facelet, int_vector& subspace)
{
    int i;
    assert(facelet.size() == subspace.size());
    for (i = 0; i < subspace.size(); i++)
    {
        if (subspace[i] == 0)
            continue;
        if (facelet[i] != subspace[i])
            return false;
    }
    return true;
}

/* position is array with last positions */
void Rotation::rotate_point(float_vector& orig_pos, float_vector& new_pos)
{
    int i;
    assert(orig_pos.size() == new_pos.size());
    for (i = 0; i < orig_pos.size(); i++)
    {
        if (i == m_xfrom)
        {
            new_pos[m_xfrom] = orig_pos[m_xfrom] * cosf(M_PI * m_angle / 180.0) -
                               orig_pos[m_xto] * sinf(M_PI * m_angle / 180.0);
            continue;
        }
        else if (i == m_xto)
        {
            new_pos[m_xto] = orig_pos[m_xto] * cosf(M_PI * m_angle / 180.0) +
                             orig_pos[m_xfrom] * sinf(M_PI * m_angle / 180.0);
            continue;
        }
        new_pos[i] = orig_pos[i];
    }
}

/* position is array with last positions */
void Rotation::rotate_facelet(int_vector& facelet, float_vector& position)
{
    int i;
    assert(facelet.size() == position.size());
    for (i = 0; i < facelet.size(); i++)
    {
        if (i == m_xfrom || i == m_xto)
        {
            position[i] = (float)facelet[i] * cosf(M_PI * m_angle / 180.0); // no need for direction with cos()
            continue;
        }
        position[i] = (float)facelet[i];
    }
}

// during rotation (also if not rotation) will show?
bool Rotation::is_facelet_visible_on_rotation(int_vector& facelet, int_vector& subspace)
{
    // must be in space before rotation and m_xto must also be inside a 0 of subspace
    assert(facelet.size() == subspace.size());
    if (!is_facelet_rotating(facelet) && is_facelet_in_space(facelet, subspace))
        return true;
    if (!is_facelet_in_space(facelet, subspace))
        return false;
    if (subspace[m_xto] != 0)
        return false;
    if (subspace[m_xfrom] != 0)
        return false;
    return true;
}

void Rotation::rotate_facelet_from(int_vector& facelet)
{
    int xfrom = facelet[m_xfrom];
    int xto = facelet[m_xto];
    facelet[m_xto] = -xfrom;
    facelet[m_xfrom] = xto;
}

// facelet is inside cutting space?
bool Rotation::is_facelet_rotating(int_vector& view)
{
    int i;
    assert(view.size() == m_cut.size());

    for (i = 0; i < view.size(); i++)
    {
        if (i == m_xfrom || i == m_xto)
            continue;
        if (m_dir[i] > 0)
        {
            if (m_cut[i] > view[i])
                return false;
        }
        else
        {
            if (m_cut[i] < view[i])
                return false;
        }
        // added to deny single face rotation
        if (m_cut[i] == view[i])
        {
            if (m_cut[i] > 0 && m_dir[i] > 0)
                return false;
            if (m_cut[i] < 0 && m_dir[i] == 0)
                return false;
        }
    }
    return true;
}

// 2 zeros needed no more, return true if inside cutting space and zores(view)={m_xfrom,m_xto}
bool Rotation::is_plane_rotating(int_vector& view)
{
    int i;
    assert(view.size() == m_cut.size());

    for (i = 0; i < view.size(); i++)
    {
        if (view[i] == 0)
        {
            if (i == m_xfrom || i == m_xto)
                continue;
            else
                return false;
        }
        if (m_dir[i] > 0)
        {
            if (m_cut[i] > view[i])
                return false;
        }
        else
        {
            if (m_cut[i] < view[i])
                return false;
        }
        // added to deny single face rotation
        if (m_cut[i] == view[i])
        {
            if (m_cut[i] > 0 && m_dir[i] > 0)
                return false;
            if (m_cut[i] < 0 && m_dir[i] == 0)
                return false;
        }
    }
    return true;
}

void Rotation::dump()
{
    int i;
    std::string sep;
    std::cout << "Rotation xfrom=x" << (m_xfrom + 1) << " xto=x" << (m_xto + 1) << "\n";

    sep = "";
    std::cout << " cut <";
    for (i = 0; i < m_cut.size(); i++)
    {
        std::cout << sep << m_cut[i];
        sep = ",";
    }
    std::cout << ">\n dir <";
    sep = "";
    for (i = 0; i < m_dir.size(); i++)
    {
        std::cout << sep << m_dir[i];
        sep = ",";
    }
    std::cout << ">\n";
}

// 2^n
int HRC::info_vertexes()
{
    int r = 1;
    return (r << m_n);
}

// n(n-1)2^(n-3)
int HRC::info_2Dboundaries()
{
    int r = m_n * (m_n - 1);
    return (r << (m_n - 3));
}

// l*l*n(n-1)2^(n-3)
int HRC::info_facelets()
{
    return m_l * m_l * info_2Dboundaries();
}

// n
int HRC::info_edges_on_vertex()
{
    return m_n;
}

// n(n-1)/2
int HRC::info_fac_on_vertex()
{
    return m_n * (m_n - 1) / 2;
}

// n-1
int HRC::info_fac_on_edge()
{
    return m_n - 1;
}

// n(n-1)(n-2)/6*2^(n-3)
int HRC::info_3Dregions()
{
    return (m_n * (m_n - 1) * (m_n - 2) / 6) << (m_n - 3);
}

HRC* HRC::in(std::istream& i)
{
    int n, l, j;
    std::string s;
    i >> n;
    i >> l;
    std::cout << "n=" << n << " l=" << l << "\n";
    if (n < 3 || l < 2)
        return NULL;
    HRC* h = new HRC(n, l);
    for (j = 0; j < h->m_max; j++)
    {
        int col;
        i >> col;
        h->set_color(j, col);
    }
    return h;
}

void HRC::out(std::ostream& o)
{
    int i;
    o << m_n << " " << m_l << "\n";
    for (i = 0; i < m_max; i++)
    {
        o << get_color(i) << " ";
    }
    o << "\n";
}

void HRC::set_color(int idx, int c)
{
    if (idx >= m_max || idx < 0)
        return;
    facelet[idx].color = c;
}

int HRC::get_color(int idx)
{
    if (idx >= m_max || idx < 0)
        return -1;
    return facelet[idx].color;
}

HRC::HRC(int n, int l) : m_n(n), m_l(l)
{
    m_max = max_pos_idx();
    facelet = new facelet_t[m_max];
    init_colors();
}

HRC::~HRC()
{
    delete (facelet);
}

int HRC::col_idx(int_vector& dv)
{
    assert(m_max > pos_idx(dv));
    return facelet[pos_idx(dv)].color;
}

// facelet position
int HRC::pos_idx(int_vector& dv)
{
    int i, j, val, xp, xq, ip, iq, bin;

    xp = xq = -1;
    bin = 0;
    j = 0;
    for (i = 0; i < m_n; i++)
    {
        if (dv[i] == m_l)
            bin |= (1 << j++);
        else if (dv[i] == -m_l)
        {
            j++;
        }
        else
        {
            val = (m_l - 1 + dv[i]) / 2;
            if (xp == -1)
            {
                ip = i;
                xp = val;
            }
            else
            {
                iq = i;
                xq = val;
            }
        }
    }
    assert(xq != -1);

    int k = 0;
    for (j = 0; j < ip; j++)
        k += (m_n - 1 - j);
    k += (iq - ip - 1);
    // CHECK if this works
    return (((xq + xp * m_l) + (m_l * m_l) * k) << (m_n - 2)) | bin;
}

int HRC::max_pos_idx()
{
    int n;
    n = (m_l * m_l * m_n * (m_n - 1)) << (m_n - 3);
    return n;
}

int_vector& HRC::pos_vect(int idx)
{
    int mod, i, j, ip, iq, l2, xp, xq;
    int_vector* dv = new int_vector(m_n);
    int* buf = new int[m_n - 2];
    l2 = m_l * m_l;
    for (i = 0; i < m_n - 2; i++)
    {
        if (idx & 1)
            buf[i] = m_l;
        else
            buf[i] = -m_l;
        idx >>= 1;
    }
    mod = idx % l2;
    xq = mod % m_l;
    xp = mod / m_l;
    idx /= l2;

    ip = 0;
    iq = -1;
    for (i = m_n - 1; i > 0; i--)
    {
        if (idx < i)
        {
            iq = ip + idx + 1;
            break;
        }
        idx -= i;
        ip++;
    }
    assert(iq > 0);

    i = 0;
    for (j = 0; j < ip; j++, i++)
        (*dv)[j] = buf[i];
    (*dv)[j++] = -m_l + 1 + 2 * xp;
    for (; j < iq; j++, i++)
        (*dv)[j] = buf[i];
    (*dv)[j++] = -m_l + 1 + 2 * xq;
    for (; j < m_n; j++, i++)
        (*dv)[j] = buf[i];

    delete buf;

    return *dv;
}

bool HRC::flet_in_space(int_vector& f, int ip, int iq, int_vector& cut, int_vector& dir)
{
    int i;
    for (i = 0; i < m_n; i++)
    {
        if (i == ip || i == iq)
            continue;
        if (dir[i] && (cut[i] > f[i]))
            return false;
        if (!dir[i] && (cut[i] < f[i]))
            return false;
        // added to deny single face rotation
        if (cut[i] == f[i])
        {
            if (cut[i] > 0 && dir[i] > 0)
                return false;
            if (cut[i] < 0 && dir[i] == 0)
                return false;
        }
    }
    return true;
}

bool HRC::flet_in_space(int idx, int ip, int iq, int_vector& cut, int_vector& dir)
{
    bool ret;
    int i;
    int_vector& f = pos_vect(idx);
    return flet_in_space(f, ip, iq, cut, dir);
}

int_vector& HRC::rot_flet(int_vector& f, int ip, int iq)
{
    int_vector* dv = new int_vector(f);
    (*dv)[iq] = f[ip];
    (*dv)[ip] = -f[iq];
    return *dv;
}

/*
    look if facelet is in moving subspace
*/
void HRC::rotate(Rotation* rot)
{
    int ip = rot->m_xfrom;
    int iq = rot->m_xto;
    rotate(ip, iq, rot->m_cut, rot->m_dir);
}

void HRC::rotate(int ip, int iq, int_vector& cut, int_vector& dir)
{
    int id1, id2; // id1=id from, id2=move to

    for (id2 = 0; id2 < m_max; id2++)
    {
        int_vector& f2 = pos_vect(id2);
        if (flet_in_space(f2, ip, iq, cut, dir))
        {
            int_vector& f1 = rot_flet(f2, iq, ip); // inverse rotation: flipped ip,iq order
            id1 = pos_idx(f1);
            facelet[id2].flag = facelet[id1].color;
        }
        else
            facelet[id2].flag = facelet[id2].color;
    }
    for (id2 = 0; id2 < m_max; id2++)
        facelet[id2].color = facelet[id2].flag;
}

void HRC::dump()
{
    int i;
    for (i = 0; i < m_max; i++)
    {
        int_vector& f = pos_vect(i);
        std::cout << i << " ";
        ::dump(f);
        std::cout << " color=" << facelet[i].color << "\n";
    }
}

void HRC::init_colors()
{
    int i, color;
    for (i = 0; i < m_max; i++)
    {
        color = (i & ((1 << m_n - 2) - 1)) | (((i >> (m_n - 2)) / (m_l * m_l)) << (m_n - 2));
        facelet[i].color = color + 1;
    }
/* debug colors */
#if 0
  int j;
  for(j=0;j<m_max;j++)
  {
    for(i=0;i<m_max;i++)
    {
      if(facelet[i].color==j)
      {
std::cout <<"facelet["<<i<<"]="<<j<<"\n";
        break;
      }
    }
  }
#endif
}
