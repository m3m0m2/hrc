// SPDX-FileCopyrightText: © 2009-2026 Mauro Meneghin
// SPDX-License-Identifier: MIT

#include <wx/frame.h>
#include <wx/panel.h>

#include "main_widget.hpp"

BEGIN_EVENT_TABLE(MainFrame, wxFrame)
EVT_COMMAND(-1, EVT_CUBE_ROTATION, MainFrame::rotate)
EVT_COMMAND(-1, EVT_CUBE_RESTART, MainFrame::restart)
EVT_COMMAND(-1, EVT_CUBE_SHUFFLE, MainFrame::shuffle)
EVT_TIMER(ID_SHUF_TIMER, MainFrame::shuffle_animation)
EVT_TIMER(ID_ROT_TIMER, MainFrame::rot_animation)
EVT_MENU(wxID_EXIT, MainFrame::OnExit)
EVT_MENU(wxID_ABOUT, MainFrame::OnAbout)
EVT_MENU(wxID_NEW, MainFrame::OnNew)
EVT_MENU(wxID_SAVE, MainFrame::OnSave)
EVT_MENU(wxID_OPEN, MainFrame::OnOpen)
EVT_MENU(wxID_ZOOM_IN, MainFrame::OnZoom)
EVT_MENU(wxID_ZOOM_OUT, MainFrame::OnZoom)
EVT_MENU(ID_ViewColors, MainFrame::OnColors)
EVT_MENU(ID_Settings, MainFrame::OnSettings)
EVT_MENU(ID_ViewCreate, MainFrame::OnCreateView)
EVT_MENU(ID_CubeInfo, MainFrame::OnInfo)
EVT_COMMAND(-1, EVT_VIEW_CLOSE, MainFrame::OnViewClose)
EVT_COMMAND(-1, EVT_VIEW_MOVEX, MainFrame::OnViewMoveX)
EVT_COMMAND(-1, EVT_VIEW_MOVEY, MainFrame::OnViewMoveY)
END_EVENT_TABLE()

BEGIN_EVENT_TABLE(ScrolledWindow, wxScrolledWindow)
END_EVENT_TABLE()

ScrolledWindow::ScrolledWindow(wxWindow* parent) : wxScrolledWindow(parent), m_parent(parent)
{
    SetBackgroundColour(*wxWHITE);

    SetWindowStyleFlag(wxFULL_REPAINT_ON_RESIZE);
}

void ScrolledWindow::keyPressed(wxKeyEvent& event)
{
}

void ScrolledWindow::OnMouse(wxMouseEvent& event)
{
    m_parent->Refresh();
}

void ScrolledWindow::OnEraseBackground(wxEraseEvent& event)
{
    wxSizer* sz = GetSizer();
    wxSizerItem* it;
    int i;
    while ((it = sz->GetItem((size_t)i)) != NULL)
    {
        wxWindow* w = it->GetWindow();
        if (w != NULL)
            w->Refresh();
        i++;
    }
}

void ScrolledWindow::OnScrollRefresh(wxScrollWinEvent& e)
{
    wxSizer* sz = GetSizer();
    sz->Layout();
    wxSizerItem* it;
    int i;
    while ((it = sz->GetItem((size_t)i)) != NULL)
    {
        wxWindow* w = it->GetWindow();
        if (w != NULL)
            w->Refresh();
        i++;
    }
    e.Skip();
}

void MainFrame::do_layout()
{
    Layout();
    m_container->Layout();
    m_container->FitInside();
    Refresh();
}

void MainFrame::OnViewClose(wxCommandEvent& ev)
{
    ViewFrame* vf = (ViewFrame*)ev.GetEventObject();
    m_contsizer->Detach(vf);
    if (vf == NULL)
        return;
    vf->Close();
    vf->Hide();
    m_contsizer->Layout();
    Layout(); // m_container->Refresh();
    m_container->FitInside();
}

void MainFrame::OnViewMoveX(wxCommandEvent& ev)
{
    int cmd = ev.GetInt();
    ViewFrame* vf_from = (ViewFrame*)ev.GetEventObject();
    wxGBSizerItem* item_from = m_contsizer->FindItem(vf_from);
    if (item_from == NULL)
        return;
    wxGBPosition pos_from = item_from->GetPos();
    wxGBPosition pos_to = pos_from;
    pos_to.SetCol(pos_to.GetCol() + cmd);
    if (pos_to.GetCol() < 0)
        pos_to.SetCol(0);
    if (pos_to == pos_from)
        return;
    wxGBSizerItem* item_to = m_contsizer->FindItemAtPosition(pos_to);
    ViewFrame* vf_to = NULL;
    if (item_to != NULL)
    {
        vf_to = (ViewFrame*)item_to->GetWindow();
        m_contsizer->Detach(vf_to);
    }
    m_contsizer->Detach(vf_from);
    m_contsizer->Add(vf_from, pos_to);
    if (item_to != NULL)
    {
        m_contsizer->Add(vf_to, pos_from);
    }
    do_layout();
}

void MainFrame::OnViewMoveY(wxCommandEvent& ev)
{
    int cmd = ev.GetInt();
    ViewFrame* vf_from = (ViewFrame*)ev.GetEventObject();
    wxGBSizerItem* item_from = m_contsizer->FindItem(vf_from);
    if (item_from == NULL)
        return;
    wxGBPosition pos_from = item_from->GetPos();
    wxGBPosition pos_to = pos_from;
    pos_to.SetRow(pos_to.GetRow() + cmd);
    if (pos_to.GetRow() < 0)
        pos_to.SetRow(0);
    if (pos_to == pos_from)
        return;
    wxGBSizerItem* item_to = m_contsizer->FindItemAtPosition(pos_to);
    ViewFrame* vf_to = NULL;
    if (item_to != NULL)
    {
        vf_to = (ViewFrame*)item_to->GetWindow();
        m_contsizer->Detach(vf_to);
    }
    m_contsizer->Detach(vf_from);
    m_contsizer->Add(vf_from, pos_to);
    if (item_to != NULL)
    {
        m_contsizer->Add(vf_to, pos_from);
    }
    do_layout();
}

void MainFrame::OnSettings(wxCommandEvent& ev)
{
    DlgSettings* dlg = new DlgSettings(this);
    int ret = dlg->ShowModal();
}

void MainFrame::OnColors(wxCommandEvent& ev)
{
    DlgColors* dlg = new DlgColors(this);
    int ret = dlg->Show(true);
}

void MainFrame::OnCreateView(wxCommandEvent& ev)
{
    DlgNewView* dlg = new DlgNewView(this, *m_hrc);
    if (dlg->ShowModal() == wxID_OK)
    {
        int_vector* view = dlg->value();
        AddView(*view);
        delete (view);
    }
    dlg->Destroy();
    Layout();
    m_container->Layout();
}

void MainFrame::OnExit(wxCommandEvent& ev)
{
    Close(true);
}

void MainFrame::OnAbout(wxCommandEvent& ev)
{
    DlgAbout* dlg = new DlgAbout(this);
    dlg->Show();

    return;
    wxString str = _("Hyper Rubik Cube ") + hrc_version + _("\nA game of Rubik Cube with 3 or more dimensions.\n") +
                   _("Developer: Mauro Meneghin mm@g1ld0.it\n") +
                   _("http://g1ld0.is-a-geek.net/hrc");
    //               _("(c) Copyright 2009, Mauro Meneghin mm@g1ld0.it");
    wxMessageBox(str, _("About HRC"), wxOK, this);
}

void MainFrame::OnInfo(wxCommandEvent& ev)
{
    DlgInfo* dlg = new DlgInfo(this, *m_hrc);
    dlg->ShowModal(); //!=wxID_OK)

    dlg->Destroy();
}

void MainFrame::reset_empty_cell()
{
    int cols, rows;
    int i, j;

    cols = m_contsizer->GetCols();
    rows = m_contsizer->GetRows();

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
        {
            wxGBSizerItem* item = m_contsizer->FindItemAtPosition(wxGBPosition(i, j));
            if (item != NULL)
            {
                ViewFrame* view = (ViewFrame*)item->GetWindow();
                if (view != NULL)
                {
                    wxSize sz = view->GetBestSize();
                    m_contsizer->SetEmptyCellSize(sz);
                    int scroll = sz.x / 3;
                    if (scroll < 10)
                        scroll = 10;
                    if (scroll > 50)
                        scroll = 50;
                    Refresh();
                    j = cols;
                    i = rows;
                    break;
                }
            }
        }
}

void MainFrame::OnZoom(wxCommandEvent& ev)
{
    bool bigger = false;
    if (ev.GetId() == wxID_ZOOM_IN)
        bigger = true;
    int cols, rows;
    int i, j;

    cols = m_contsizer->GetCols();
    rows = m_contsizer->GetRows();

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
        {
            wxGBSizerItem* item = m_contsizer->FindItemAtPosition(wxGBPosition(i, j));
            if (item != NULL)
            {
                ViewFrame* view = (ViewFrame*)item->GetWindow();
                if (view != NULL)
                {
                    view->zoom(bigger);
                }
            }
        }

    Layout();
    reset_empty_cell();
    do_layout();
}

void MainFrame::OnNew(wxCommandEvent& ev)
{
    DlgNewCube* dlg = new DlgNewCube(this);
    int n, i;
    if (dlg->ShowModal() != wxID_OK)
    {
        dlg->Destroy();
        return;
    }
    n = dlg->m_n;
    start_new(dlg->m_n, dlg->m_l);
    dlg->Destroy();
    if (n > 2 && n < 5)
    {
        int_vector view; //=cw->int_value();
        for (i = 0; i < n; i++)
            view.push_back(0);
        AddView(view);
    }
}

void MainFrame::start_new(int n, int l)
{
    // destroy all old views
    new_cube(n, l);
    new_board();
}

// after creating a new m_hrc
void MainFrame::new_board()
{
    m_contsizer->Clear(true);
    RotWidget* new_rw = new RotWidget(this, m_hrc->m_n, m_hrc->m_l);
    wxString title = wxString::Format(_T("HRC: Cube %d^%d"), m_hrc->m_l, m_hrc->m_n);
    SetTitle(title);
    if (m_rw != NULL)
    {
        m_sizer->Replace(m_rw, new_rw);
        m_rw->Destroy();
    }
    else
    {
        m_sizer->Add(new_rw, 0, wxEXPAND);
    }
    m_rw = new_rw;
    m_rot = m_rw->get_rot();
    global_colors.alloc(m_hrc->info_2Dboundaries() + 1);
    Layout();
}

void MainFrame::OnSave(wxCommandEvent& ev)
{
    wxFileDialog dlg(this, _("Save as"), _(""), _(""), _("*.*"), wxFD_SAVE);
    dlg.SetWildcard(_("Cube files (*.cube)|*.cube|All files (*)|*"));
    if (dlg.ShowModal() != wxID_OK)
        return;
    wxString filename = dlg.GetFilename();
    int pos = filename.rfind(_(".cube")); //+5-filename.Len();
    if (dlg.GetFilterIndex() == 0 && (pos < 0 || pos + 5 - filename.Len() != 0))
    {
        filename += _(".cube");
    }

    wxFileName fn(dlg.GetDirectory(), filename);
    if (fn.FileExists())
    {
        std::cout << "warning file exists, overwriting\n";
    }
    std::ofstream file; //(fn.GetFullPath().mb_str());
    file.open(fn.GetFullPath().mb_str());
    m_hrc->out(file);
    file.close();
}

void MainFrame::OnOpen(wxCommandEvent& ev)
{
    wxFileDialog dlg(this, _("Open"), _(""), _(""), _("*.*"), wxFD_OPEN);
    dlg.SetWildcard(_("Cube files (*.cube)|*.cube|All files (*)|*"));
    if (dlg.ShowModal() != wxID_OK)
        return;
    wxFileName fn(dlg.GetDirectory(), dlg.GetFilename());
    if (!fn.FileExists())
    {
        std::cout << "warning file " << fn.GetFullPath().mb_str() << " doesn't exists\n";
        return;
    }
    std::ifstream file; //(fn.GetFullPath().mb_str());
    file.open(fn.GetFullPath().mb_str(), std::ios::in);
    if (!file.is_open())
    {
        std::cout << "warning cannot read file " << fn.GetFullPath().mb_str() << "\n";
        return;
    }
    m_hrc = HRC::in(file);
    file.close();
    new_board();

    int i, n = m_hrc->m_n;
    if (n > 2 && n < 5)
    {
        int_vector view; //=cw->int_value();
        for (i = 0; i < n; i++)
            view.push_back(0);
        AddView(view);
    }
}

void MainFrame::shuffle_animation(wxTimerEvent& ev)
{
    static int counter = 0;
    if (counter >= m_nshuf)
    {
        m_shuf_timer.Stop();
        counter = 0;
        m_anim_dt = m_time_rot; // 200
        return;
    }
    if (m_rot->m_angle > 0 || m_rot_timer.IsRunning())
        return;
    counter++;
    m_rot->random(m_hrc->m_n, m_hrc->m_l);
    m_anim_dt = m_time_shuf; // 100
    wxCommandEvent e;
    rotate(e);
}

void MainFrame::rot_animation(wxTimerEvent& ev)
{
    int i;
    m_rot->m_angle += m_anim_dangle;
    if (m_rot->m_angle >= 89.9)
    {
        m_rot_timer.Stop();
        m_hrc->rotate(m_rot);
        m_rot->m_angle = 0.0;
    }
    Refresh();
}

void MainFrame::rotate(wxCommandEvent& ev)
{
    m_rot_timer.Start(m_anim_dt);
}

void MainFrame::restart(wxCommandEvent& ev)
{
    m_hrc->init_colors();
    Refresh();
}

void MainFrame::shuffle(wxCommandEvent& ev)
{
    m_shuf_timer.Start(m_time_shuf);
}

void MainFrame::AddView(int_vector& view)
{

    int cols = m_contsizer->GetCols();
    int rows = m_contsizer->GetRows();
    int i, j;

    ViewFrame* vf = new ViewFrame(m_container, *m_hrc, view);
    vf->set_rot(m_rot);

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
        {
            wxGBSizerItem* item = m_contsizer->FindItemAtPosition(wxGBPosition(i, j));
            if (item != NULL)
            {
                ViewFrame* vfsz = (ViewFrame*)item->GetWindow();
                if (vfsz != NULL)
                {
                    wxSize sz = vfsz->GetBestSize();
                    vf->SetPixel(sz.x);
                    i = rows;
                    j = cols;
                    break;
                }
            }
        }

    if (cols < m_ncols)
        cols = m_ncols;

    i = rows - 1;
    if (i < 0)
        i = 0;

    for (j = cols - 1; j >= 0; j--)
    {
        wxGBSizerItem* item = m_contsizer->FindItemAtPosition(wxGBPosition(i, j));
        if (item != NULL)
            break;
    }
    if (j == cols - 1)
        m_contsizer->Add(vf, wxGBPosition(i + 1, 0));
    else
        m_contsizer->Add(vf, wxGBPosition(i, j + 1));
    do_layout();
}

MainFrame::MainFrame() :                                            // const wxString& title):
                         wxFrame(NULL, wxID_ANY, _T("HRC"),         // title,
                                 wxPoint(0, 50), wxSize(1000, 700), // wxDefaultSize,
                                 wxDEFAULT_FRAME_STYLE |
                                     wxNO_FULL_REPAINT_ON_RESIZE |
                                     wxCLIP_CHILDREN | wxWANTS_CHARS),
                         m_hrc(NULL), m_rot_timer(this, ID_ROT_TIMER), m_shuf_timer(this, ID_SHUF_TIMER)
{
    m_anim_dangle = 10; // animation
    m_anim_dt = 200;    // animation time
    load_settings();
    init();
    SetIcon(wxIcon(icon_xpm));

    wxMenuBar* mb = new wxMenuBar;
    wxMenu* cube_menu = new wxMenu;
    cube_menu->Append(wxID_NEW, _("&New\tCtrl-N"));
    cube_menu->Append(wxID_SAVE, _("&Save as\tCtrl-S"));
    cube_menu->Append(wxID_OPEN, _("&Open\tCtrl-O"));
    cube_menu->Append(ID_CubeInfo, _("Info...\tAlt-I"));
    cube_menu->AppendSeparator();
    cube_menu->Append(wxID_EXIT, _("E&xit\tCtrl-X"));
    wxMenu* view_menu = new wxMenu;
    view_menu->Append(ID_ViewCreate, _("Add &View...\tCtrl-V"));
    view_menu->Append(ID_ViewColors, _("&Colors...\tCtrl-C"));
    view_menu->AppendSeparator();
    view_menu->Append(wxID_ZOOM_IN, _("Zoom In\tCtrl++"));
    view_menu->Append(wxID_ZOOM_OUT, _("Zoom Out\tCtrl+-"));
    view_menu->AppendSeparator();
    view_menu->Append(ID_Settings, _("Se&ttings...\tCtrl-T"));
    wxMenu* help_menu = new wxMenu;
    help_menu->Append(wxID_ABOUT, _("About..."));
    mb->Append(cube_menu, _("&Cube"));
    mb->Append(view_menu, _("&View"));
    mb->Append(help_menu, _("&Help"));

    SetMenuBar(mb);
    SetMinSize(wxSize(400, 500));

    m_sizer = new wxBoxSizer(wxVERTICAL);

    m_container = new ScrolledWindow(this);
    m_sizer->Add(m_container, 1, wxEXPAND);

    m_contsizer = new wxGridBagSizer();
    m_container->SetAutoLayout(true);
    m_container->SetSizer(m_contsizer);

    m_container->SetScrollbars(20, 20, 50, 50);

    m_rw = NULL;
    int n = 4, l = 3;
    start_new(n, l);

    int_vector view; //=cw->int_value();
    view.push_back(0);
    view.push_back(0);
    view.push_back(0);
    view.push_back(0);
    AddView(view);
    view[3] = l;
    AddView(view);
    view[2] = l;
    AddView(view);

    reset_empty_cell();
    SetAutoLayout(true);
    SetSizer(m_sizer);
    m_sizer->Fit(this);
    m_sizer->SetSizeHints(this);
    load_settings();

    if (!global_cfg->is_reg())
    {
        view_menu->Enable(ID_Settings, false);
        view_menu->Enable(ID_ViewColors, false);
        cube_menu->Enable(wxID_NEW, false);
        cube_menu->Enable(wxID_OPEN, false);
        m_rw->disable();
    }
}

void MainFrame::init()
{
    int argc = 1;
    char* argv[1] = {wxString((wxTheApp->argv)[0]).char_str()};

    glutInit(&argc, argv);
}

void MainFrame::new_cube(int n, int l)
{
    if (m_hrc != NULL)
    {
        delete m_hrc;
        // destroy all views
    }
    m_hrc = new HRC(n, l);
}

void MainFrame::save_settings()
{
    if (global_cfg == NULL)
        return;
    wxConfig* cfg = global_cfg->get_cfg();
    if (cfg == NULL)
        return;
    wxSize sz = GetSize();
    wxString key = _T("/Settings/FrameWidth");
    cfg->Write(key, sz.x);
    key = _T("/Settings/FrameHeight");
    cfg->Write(key, sz.y);
    key = _T("/Settings/ViewCols");
    cfg->Write(key, m_ncols);
    key = _T("/Settings/NShuf");
    cfg->Write(key, m_nshuf);
    key = _T("/Settings/TimeShuf");
    cfg->Write(key, m_time_shuf);
    key = _T("/Settings/TimeRot");
    cfg->Write(key, m_time_rot);

    cfg->Flush();
}

void MainFrame::load_settings()
{
    default_settings();
    if (global_cfg == NULL)
        return;
    wxConfig* cfg = global_cfg->get_cfg();
    if (cfg == NULL)
        return;
    int value;
    wxSize sz;
    wxString key = _T("/Settings/FrameWidth");
    if (cfg->Read(key, &sz.x))
    {
        key = _T("/Settings/FrameHeight");
        if (cfg->Read(key, &sz.y))
            SetSize(sz);
    }
    key = _T("/Settings/ViewCols");
    if (cfg->Read(key, &value))
        m_ncols = value;
    key = _T("/Settings/NShuf");
    if (cfg->Read(key, &value))
        m_nshuf = value;
    key = _T("/Settings/TimeShuf");
    if (cfg->Read(key, &value))
        m_time_shuf = value;
    key = _T("/Settings/TimeRot");
    if (cfg->Read(key, &value))
        m_time_rot = value;

    Refresh();
}

void MainFrame::default_settings()
{
    SetSize(wxSize(1000, 700));
    m_ncols = 3;
    m_nshuf = 5;
    m_time_shuf = 100;
    m_time_rot = 200;
    Refresh();
}

int MainFrame::get_view_cols()
{
    return m_ncols;
}
int MainFrame::get_nshuf()
{
    if (m_rw == NULL)
        return 0;
    return m_nshuf;
}
int MainFrame::get_time_shuf()
{
    return m_time_shuf;
}
int MainFrame::get_time_rot()
{
    return m_time_rot;
}
void MainFrame::set_view_cols(int val)
{
    m_ncols = val;
}
void MainFrame::set_nshuf(int val)
{
    m_nshuf = val;
}
void MainFrame::set_time_shuf(int val)
{
    m_time_shuf = val;
}
void MainFrame::set_time_rot(int val)
{
    m_time_rot = val;
}
