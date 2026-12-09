#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Multiline_Input.H>
#include <FL/Fl_Multiline_Output.H>
#include <FL/Fl_Output.H>
#include <FL/Fl_Secret_Input.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Text_Display.H>
#include <FL/fl_ask.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_PNG_Image.H>

#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <windows.h>

#include "api/musthub_api.h"

class AvatarBox;
class CardList;

static musthub::MustHubApi* g_api  = nullptr;
static CardList*            g_boardCards    = nullptr;
static CardList*            g_postCards    = nullptr;
static std::vector<musthub::PostInfo> g_posts;
static Fl_Choice*          g_boardChoice = nullptr;
static Fl_Input*           g_titleInput  = nullptr;
static Fl_Multiline_Input* g_bodyInput   = nullptr;
static std::vector<int>    g_choiceIds;
static Fl_Group*            g_panelDetail  = nullptr;
static Fl_Box*              g_detailTitle  = nullptr;
static Fl_Box*              g_detailMeta   = nullptr;
static Fl_Text_Display*     g_detailBody   = nullptr;
static Fl_Text_Buffer*      g_bodyBuf      = nullptr;
static CardList*            g_replyCards   = nullptr;
static Fl_Box*              g_detailEmpty  = nullptr;
static int                  g_detailPostId = 0;
static int                  g_detailSource = 0;
static Fl_Multiline_Input*  g_replyInput   = nullptr;
static Fl_Button*           g_likeBtn      = nullptr;
static Fl_Button*           g_dislikeBtn   = nullptr;
static Fl_Button*           g_favBtn       = nullptr;
static Fl_Button*           g_reportBtn    = nullptr;
static Fl_Output*           g_userLabel    = nullptr;
static Fl_Button*           g_logoutBtn    = nullptr;
static AvatarBox*           g_avatar       = nullptr;
static CardList*            g_hotCards     = nullptr;
static Fl_Box*              g_hotEmpty     = nullptr;
static Fl_Box*              g_previewCard  = nullptr;
static Fl_Box*              g_previewTitle = nullptr;
static Fl_Box*              g_previewMeta  = nullptr;
static Fl_Text_Display*     g_previewBody  = nullptr;
static Fl_Text_Buffer*      g_previewBuf   = nullptr;
static Fl_Button*           g_previewBtn   = nullptr;
static int                  g_previewPostId = 0;
static std::vector<musthub::PostInfo> g_hotPosts;
static CardList*            g_centerCards  = nullptr;
static std::vector<musthub::PostInfo> g_myPosts;
static std::vector<musthub::ReplyInfo> g_myReplies;
static std::vector<musthub::PostInfo> g_myFavourites;
static int                  g_centerMode    = 0;
static Fl_Button*           g_navHome       = nullptr;
static Fl_Button*           g_navHot        = nullptr;
static Fl_Button*           g_navNew        = nullptr;
static Fl_Button*           g_navCenter     = nullptr;
static Fl_Group*            g_panelHome     = nullptr;
static Fl_Group*            g_panelHot      = nullptr;
static Fl_Group*            g_panelNew      = nullptr;
static Fl_Group*            g_panelCenter   = nullptr;
static Fl_Group*            g_centerLogin   = nullptr;
static Fl_Group*            g_centerReg     = nullptr;
static Fl_Group*            g_centerMain    = nullptr;
static Fl_Input*            g_centerUser    = nullptr;
static Fl_Secret_Input*     g_centerPass    = nullptr;
static Fl_Input*            g_centerRegUser    = nullptr;
static Fl_Secret_Input*     g_centerRegPass    = nullptr;
static Fl_Secret_Input*     g_centerRegConfirm = nullptr;
static Fl_Box*              g_centerHeading = nullptr;
static Fl_Button*           g_btnMyPosts    = nullptr;
static Fl_Button*           g_btnMyReplies  = nullptr;
static Fl_Button*           g_btnMyFavs     = nullptr;
static Fl_Group*            g_newForm       = nullptr;
static Fl_Group*            g_newPrompt     = nullptr;
static Fl_PNG_Image*        g_iconHome      = nullptr;
static Fl_PNG_Image*        g_iconHomeSel   = nullptr;
static Fl_PNG_Image*        g_iconHot       = nullptr;
static Fl_PNG_Image*        g_iconHotSel    = nullptr;
static Fl_PNG_Image*        g_iconNew       = nullptr;
static Fl_PNG_Image*        g_iconNewSel    = nullptr;
static Fl_PNG_Image*        g_iconCenter    = nullptr;
static Fl_PNG_Image*        g_iconCenterSel = nullptr;
static Fl_Box*              g_status        = nullptr;
static std::string          g_statusHint;
static Fl_Box*              g_sidebarBg     = nullptr;
static Fl_Box*              g_winBg         = nullptr;
static Fl_Box*              g_statusDivider = nullptr;
static Fl_Button*           g_replyBtn      = nullptr;
static Fl_Button*           g_submitBtn     = nullptr;
static Fl_Box*              g_repliesHeading = nullptr;
static Fl_Button*           g_backBtn        = nullptr;
static Fl_Box*              g_newHeading     = nullptr;
static Fl_Box*              g_newPromptMsg   = nullptr;
static Fl_Button*           g_newPromptBtn   = nullptr;
static Fl_Box*              g_loginHeading   = nullptr;
static Fl_Button*           g_loginBtn       = nullptr;
static Fl_Box*              g_loginHint      = nullptr;
static Fl_Button*           g_loginRegLink   = nullptr;
static Fl_Box*              g_regHeading     = nullptr;
static Fl_Button*           g_regSubmitBtn   = nullptr;
static Fl_Button*           g_regBackLink    = nullptr;

// ---- custom rounded card / soft-button boxes ----

static void roundRectFill(int x, int y, int w, int h, int r)
{
    if (w <= 0 || h <= 0) return;
    if (r <= 0) { fl_rectf(x, y, w, h); return; }
    int d = r * 2;
    if (d > w) d = w;
    if (d > h) d = h;
    if (d <= 1) { fl_rectf(x, y, w, h); return; }
    if (w > d) fl_rectf(x + d / 2, y, w - d, h);
    if (h > d) fl_rectf(x, y + d / 2, w, h - d);
    fl_pie(x, y, d, d, 90.0, 180.0);
    fl_pie(x + w - d, y, d, d, 0.0, 90.0);
    fl_pie(x + w - d, y + h - d, d, d, 270.0, 360.0);
    fl_pie(x, y + h - d, d, d, 180.0, 270.0);
}

static void roundRectOutline(int x, int y, int w, int h, int r)
{
    if (w <= 0 || h <= 0) return;
    if (r <= 0) { fl_rect(x, y, w, h); return; }
    int d = r * 2;
    if (d > w) d = w;
    if (d > h) d = h;
    if (d <= 1) { fl_rect(x, y, w, h); return; }
    fl_arc(x, y, d, d, 90.0, 180.0);
    fl_arc(x + w - d, y, d, d, 0.0, 90.0);
    fl_arc(x + w - d, y + h - d, d, d, 270.0, 360.0);
    fl_arc(x, y + h - d, d, d, 180.0, 270.0);
    if (w > d)
    {
        fl_xyline(x + d / 2, y, x + w - d / 2 - 1);
        fl_xyline(x + d / 2, y + h - 1, x + w - d / 2 - 1);
    }
    if (h > d)
    {
        fl_yxline(x, y + d / 2, y + h - d / 2 - 1);
        fl_yxline(x + w - 1, y + d / 2, y + h - d / 2 - 1);
    }
}

static void cardBoxDraw(int x, int y, int w, int h, Fl_Color)
{
    const int r = 10;
    const int s = 4;
    int cw = w - s;
    int ch = h - s;
    if (cw <= 0) cw = 1;
    if (ch <= 0) ch = 1;

    fl_color(fl_rgb_color(225, 227, 230));
    roundRectFill(x + s, y + s, cw, ch, r);

    fl_color(FL_WHITE);
    roundRectFill(x, y, cw, ch, r);

    fl_color(fl_rgb_color(217, 222, 229));
    roundRectOutline(x, y, cw, ch, r);
}

static void softBtnDraw(int x, int y, int w, int h, Fl_Color c)
{
    fl_color(c);
    roundRectFill(x, y, w, h, 6);
    fl_color(fl_rgb_color(217, 222, 229));
    roundRectOutline(x, y, w, h, 6);
}

static void softBtnDownDraw(int x, int y, int w, int h, Fl_Color)
{
    fl_color(fl_rgb_color(226, 229, 233));
    roundRectFill(x, y, w, h, 6);
    fl_color(fl_rgb_color(217, 222, 229));
    roundRectOutline(x, y, w, h, 6);
}

static void solidFillDraw(int x, int y, int w, int h, Fl_Color c)
{
    fl_color(c);
    roundRectFill(x, y, w, h, 8);
}

static void navSelDraw(int x, int y, int w, int h, Fl_Color c)
{
    fl_color(c);
    roundRectFill(x, y, w, h, 8);
    fl_color(fl_rgb_color(201, 214, 232));
    roundRectOutline(x, y, w, h, 8);
}

static void flatFillDraw(int x, int y, int w, int h, Fl_Color c)
{
    fl_color(c);
    fl_rectf(x, y, w, h);
}

static void primaryFillDraw(int x, int y, int w, int h, Fl_Color c)
{
    fl_color(c);
    roundRectFill(x, y, w, h, 8);
}

static const Fl_Boxtype CARD_BOX      = (Fl_Boxtype)(FL_FREE_BOXTYPE + 0);
static const Fl_Boxtype SOFT_BTN_BOX  = (Fl_Boxtype)(FL_FREE_BOXTYPE + 1);
static const Fl_Boxtype SOFT_BTN_DOWN = (Fl_Boxtype)(FL_FREE_BOXTYPE + 2);
static const Fl_Boxtype NAV_BOX       = (Fl_Boxtype)(FL_FREE_BOXTYPE + 3);
static const Fl_Boxtype PRIMARY_BOX   = (Fl_Boxtype)(FL_FREE_BOXTYPE + 4);
static const Fl_Boxtype SIDEBAR_BOX   = (Fl_Boxtype)(FL_FREE_BOXTYPE + 5);
static const Fl_Boxtype NAV_SEL_BOX   = (Fl_Boxtype)(FL_FREE_BOXTYPE + 6);

static void registerBoxes()
{
    Fl::set_boxtype(CARD_BOX,      cardBoxDraw,      1, 1, 6, 6);
    Fl::set_boxtype(SOFT_BTN_BOX,  softBtnDraw,      1, 1, 2, 2);
    Fl::set_boxtype(SOFT_BTN_DOWN, softBtnDownDraw,  1, 1, 2, 2);
    Fl::set_boxtype(NAV_BOX,       solidFillDraw,    1, 1, 2, 2);
    Fl::set_boxtype(PRIMARY_BOX,   primaryFillDraw,  1, 1, 2, 2);
    Fl::set_boxtype(SIDEBAR_BOX,   flatFillDraw,     0, 0, 0, 0);
    Fl::set_boxtype(NAV_SEL_BOX,   navSelDraw,       1, 1, 2, 2);
}

static std::string formatTime(long long ts);
static void clearPreview();

// Collapse whitespace/newlines and truncate for a compact card summary.
static std::string summarizeText(const std::string& s, size_t maxLen)
{
    std::string out;
    bool prevSpace = false;
    for (size_t i = 0; i < s.size(); ++i)
    {
        char c = s[i];
        if (c == '\n' || c == '\r' || c == '\t' || c == ' ')
        {
            if (!out.empty() && !prevSpace) { out += ' '; prevSpace = true; }
        }
        else
        {
            out += c;
            prevSpace = false;
        }
    }
    while (!out.empty() && out[out.size() - 1] == ' ') out.erase(out.size() - 1);
    if (out.size() > maxLen)
    {
        out = out.substr(0, maxLen);
        out += "...";
    }
    return out;
}

// One card inside a CardList.
struct CardEntry
{
    int         id;      // postId (or target postId for replies)
    int         rank;    // ranking number (1..N) when rank style is used; 0 otherwise
    std::string title;   // bold first line (post title); ignored in reply style
    std::string meta;    // gray small line (author + time)
    std::string body;    // main text (summary for posts, reply body for replies)
    std::string stats;   // gray footer (likes/dislikes/replies); ignored in reply style
    std::string score;   // right-aligned hot score text (rank style only)

    CardEntry() : id(0), rank(0) {}
};

// A vertically scrollable list of white rounded cards. Visual modes:
//   post  style -> title / meta / summary / stats
//   reply style -> meta / body
//   rank  style -> rank number / title / meta / stats / right-aligned score
// Clicking a card stores its id and fires the widget callback.
class CardList : public Fl_Widget
{
public:
    CardList(int X, int Y, int W, int H)
        : Fl_Widget(X, Y, W, H), _replyStyle(false), _rankStyle(false), _boardStyle(false),
          _scroll(0), _hover(-1), _clickedId(0), _selectedId(0), _dragging(false)
    {
        box(FL_NO_BOX);
    }

    void replyStyle(bool v) { _replyStyle = v; _rankStyle = false; _scroll = 0; _clickedId = 0; redraw(); }
    void rankStyle(bool v)  { _rankStyle = v;  _replyStyle = false; _scroll = 0; _clickedId = 0; redraw(); }
    void boardStyle(bool v) { _boardStyle = v; _replyStyle = false; _rankStyle = false; _scroll = 0; _clickedId = 0; redraw(); }

    void setSelected(int id) { _selectedId = id; redraw(); }
    int  selectedId() const  { return _selectedId; }

    void clear()
    {
        _items.clear();
        _scroll = 0;
        _hover = -1;
        _clickedId = 0;
        _selectedId = 0;
        redraw();
    }

    void setItems(const std::vector<CardEntry>& items)
    {
        _items = items;
        _scroll = 0;
        _hover = -1;
        _clickedId = 0;
        _selectedId = 0;
        redraw();
    }

    int clickedId() const { return _clickedId; }

protected:
    enum { PAD = 6, GAP = 12, SBW = 10 };

    int cardH() const { return _boardStyle ? 48 : (_replyStyle ? 78 : (_rankStyle ? 96 : 112)); }
    int step()  const { return cardH() + GAP; }

    int contentH() const
    {
        if (_items.empty()) return 0;
        return (int)_items.size() * step() - GAP + 2 * PAD;
    }

    bool needScroll() const { return contentH() > h(); }
    int  maxScroll() const { int m = contentH() - h(); return m > 0 ? m : 0; }

    int cardTop(int i) const { return PAD + i * step(); }

    int cardAt(int relY) const
    {
        if (_items.empty()) return -1;
        int i = (relY - PAD) / step();
        if (i < 0 || i >= (int)_items.size()) return -1;
        return i;
    }

    void draw() override
    {
        int X = x(), Y = y(), W = w(), H = h();
        fl_push_clip(X, Y, W, H);

        int cw = W - 2 * PAD - (needScroll() ? SBW : 0);

        for (size_t i = 0; i < _items.size(); ++i)
        {
            int cy = Y + cardTop((int)i) - _scroll;
            int ch = cardH();
            if (cy + ch < Y || cy > Y + H) continue;
            drawCard(X + PAD, cy, cw, ch, (int)i);
        }

        if (needScroll()) drawScrollbar(X, Y, W, H);

        fl_pop_clip();
    }

    void drawCard(int cx, int cy, int cw, int ch, int idx)
    {
        const CardEntry& e = _items[idx];
        const int r = 10;

        if (_boardStyle)
        {
            bool sel = (e.id == _selectedId);
            fl_color(sel ? fl_rgb_color(232, 239, 247) : fl_rgb_color(236, 238, 241));
            roundRectFill(cx, cy, cw, ch, r);
            fl_color(sel ? fl_rgb_color(201, 214, 232) : fl_rgb_color(217, 222, 229));
            roundRectOutline(cx, cy, cw, ch, r);

            std::string label = std::to_string(e.rank) + "  " + e.title;
            fl_font(FL_HELVETICA_BOLD, 14);
            fl_color(sel ? fl_rgb_color(47, 79, 143) : fl_rgb_color(75, 85, 99));
            fl_draw(label.c_str(), cx + 16, cy + 6, cw - 32, ch - 12,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
            return;
        }

        // light shadow
        fl_color(fl_rgb_color(226, 228, 232));
        roundRectFill(cx + 2, cy + 2, cw, ch, r);
        // white body
        fl_color(FL_WHITE);
        roundRectFill(cx, cy, cw, ch, r);
        // thin border
        fl_color(fl_rgb_color(217, 222, 229));
        roundRectOutline(cx, cy, cw, ch, r);

        int tx = cx + 14;
        int tw = cw - 28;
        if (tw < 4) tw = 4;

        if (_replyStyle)
        {
            fl_font(FL_HELVETICA, 11);
            fl_color(fl_rgb_color(110, 116, 128));
            fl_draw(e.meta.c_str(), tx, cy + 12, tw, 16,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            fl_font(FL_HELVETICA, 15);
            fl_color(fl_rgb_color(55, 65, 81));
            fl_draw(e.body.c_str(), tx, cy + 32, tw, ch - 32 - 8,
                    FL_ALIGN_LEFT | FL_ALIGN_TOP | FL_ALIGN_CLIP | FL_ALIGN_WRAP);
        }
        else if (_rankStyle)
        {
            // rank number on the left (1st place highlighted)
            fl_font(FL_HELVETICA_BOLD, 20);
            fl_color(e.rank == 1 ? fl_rgb_color(217, 119, 6) : fl_rgb_color(150, 156, 164));
            std::string rn = std::to_string(e.rank);
            fl_draw(rn.c_str(), cx + 16, cy + 20, 44, 56,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            int rx = cx + 64;
            int rw = cw - 64 - 14;
            if (rw < 4) rw = 4;

            fl_font(FL_HELVETICA_BOLD, 15);
            fl_color(fl_rgb_color(40, 44, 52));
            fl_draw(e.title.c_str(), rx, cy + 10, rw, 20,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            fl_font(FL_HELVETICA, 11);
            fl_color(fl_rgb_color(110, 116, 128));
            fl_draw(e.meta.c_str(), rx, cy + 32, rw, 16,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            fl_font(FL_HELVETICA, 12);
            fl_color(fl_rgb_color(110, 116, 128));
            fl_draw(e.stats.c_str(), rx, cy + 52, rw, 16,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            if (!e.score.empty())
            {
                fl_font(FL_HELVETICA_BOLD, 14);
                fl_color(fl_rgb_color(37, 99, 235));
                fl_draw(e.score.c_str(), cx + cw - 14 - 140, cy + 10, 140, 20,
                        FL_ALIGN_RIGHT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
            }
        }
        else
        {
            fl_font(FL_HELVETICA_BOLD, 16);
            fl_color(fl_rgb_color(40, 44, 52));
            fl_draw(e.title.c_str(), tx, cy + 12, tw, 22,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            fl_font(FL_HELVETICA, 11);
            fl_color(fl_rgb_color(110, 116, 128));
            fl_draw(e.meta.c_str(), tx, cy + 36, tw, 16,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);

            fl_font(FL_HELVETICA, 15);
            fl_color(fl_rgb_color(90, 96, 105));
            fl_draw(e.body.c_str(), tx, cy + 56, tw, 32,
                    FL_ALIGN_LEFT | FL_ALIGN_TOP | FL_ALIGN_CLIP | FL_ALIGN_WRAP);

            fl_font(FL_HELVETICA, 12);
            fl_color(fl_rgb_color(110, 116, 128));
            fl_draw(e.stats.c_str(), tx, cy + ch - 24, tw, 16,
                    FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
        }
    }

    void drawScrollbar(int X, int Y, int W, int H)
    {
        fl_color(fl_rgb_color(233, 235, 238));
        fl_rectf(X + W - SBW, Y, SBW, H);

        int total = contentH();
        if (total <= 0) total = 1;
        int viewH = H;
        int thumbH = (int)((long long)viewH * viewH / total);
        if (thumbH < 20) thumbH = 20;
        int ms = maxScroll();
        int thumbY = Y + (ms == 0 ? 0 : (int)((long long)_scroll * (viewH - thumbH) / ms));

        fl_color(fl_rgb_color(186, 192, 200));
        roundRectFill(X + W - SBW + 2, thumbY, SBW - 4, thumbH, 4);
    }

    int handle(int ev) override
    {
        switch (ev)
        {
        case FL_PUSH:
        {
            int mx = Fl::event_x(), my = Fl::event_y();
            if (needScroll() && mx >= x() + w() - SBW)
            {
                _dragging = true;
                _dragStartY = my;
                _dragStartScroll = _scroll;
                return 1;
            }
            int relY = my - y() + _scroll;
            int idx = cardAt(relY);
            _hover = (idx >= 0) ? idx : -1;
            return 1;
        }
        case FL_DRAG:
        {
            if (_dragging)
            {
                int total = contentH();
                if (total <= 0) total = 1;
                int viewH = h();
                int thumbH = (int)((long long)viewH * viewH / total);
                if (thumbH < 20) thumbH = 20;
                int ms = maxScroll();
                int denom = viewH - thumbH;
                if (denom < 1) denom = 1;
                int dy = Fl::event_y() - _dragStartY;
                _scroll = _dragStartScroll + (int)((long long)dy * ms / denom);
                if (_scroll < 0) _scroll = 0;
                if (_scroll > ms) _scroll = ms;
                redraw();
                return 1;
            }
            return 1;
        }
        case FL_RELEASE:
        {
            _dragging = false;
            if (_hover >= 0 && _hover < (int)_items.size())
            {
                _clickedId = _items[_hover].id;
                _hover = -1;
                do_callback();
            }
            return 1;
        }
        case FL_MOUSEWHEEL:
        {
            if (!needScroll()) return 0;
            int dy = Fl::event_dy();
            _scroll -= dy * 30;
            if (_scroll < 0) _scroll = 0;
            int ms = maxScroll();
            if (_scroll > ms) _scroll = ms;
            redraw();
            return 1;
        }
        case FL_LEAVE:
            _hover = -1;
            return 1;
        default:
            return Fl_Widget::handle(ev);
        }
    }

private:
    bool _replyStyle;
    bool _rankStyle;
    bool _boardStyle;
    int  _scroll;
    int  _hover;
    int  _clickedId;
    int  _selectedId;
    bool _dragging;
    int  _dragStartY;
    int  _dragStartScroll;
    std::vector<CardEntry> _items;
};

static CardEntry makePostCard(const musthub::PostInfo& p)
{
    CardEntry e;
    e.id    = p.postId;
    e.title = p.title;
    e.meta  = p.author + "   " + formatTime(p.createdAt);
    e.body  = summarizeText(p.body, 140);
    e.stats = "♥ " + std::to_string(p.likes) + "    ↓ " + std::to_string(p.dislikes)
            + "    ✎ " + std::to_string(p.replyCount);
    return e;
}

static CardEntry makeReplyCard(const musthub::ReplyInfo& r)
{
    CardEntry e;
    e.id    = r.postId;
    e.meta  = r.author + "   " + formatTime(r.createdAt);
    e.body  = r.body;
    return e;
}

static double computeHotScore(const musthub::PostInfo& p)
{
    double raw = p.likes * 3.0 - p.dislikes * 2.0 + p.replyCount * 2.0;
    double inactiveDays = (std::time(nullptr) - p.lastActivityAt) / 86400.0;
    if (inactiveDays < 0.0) inactiveDays = 0.0;
    double base = 1.0 + inactiveDays / 2.0;
    return raw / std::pow(base, 0.8);
}

static std::string formatScore(double v)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "Score %.2f", v);
    return std::string(buf);
}

static CardEntry makeRankCard(const musthub::PostInfo& p, int rank)
{
    CardEntry e;
    e.id    = p.postId;
    e.rank  = rank;
    e.title = p.title;
    e.meta  = p.author + "   " + formatTime(p.createdAt);
    e.stats = "♥ " + std::to_string(p.likes) + "    ↓ " + std::to_string(p.dislikes)
            + "    ✎ " + std::to_string(p.replyCount);
    e.score = formatScore(computeHotScore(p));
    return e;
}

static CardEntry makeBoardCard(const musthub::BoardInfo& b, int rank)
{
    CardEntry e;
    e.id    = b.boardId;
    e.rank  = rank;
    e.title = b.boardName;
    return e;
}

static bool fileExists(const char* path)
{
    if (!path) return false;
    std::ifstream f(path);
    return f.good();
}

static Fl_PNG_Image* loadIcon(const char* path)
{
    if (!fileExists(path)) return nullptr;
    return new Fl_PNG_Image(path);
}

static int totalPostCount()
{
    int total = 0;
    std::vector<musthub::BoardInfo> boards = g_api->boards();
    for (size_t i = 0; i < boards.size(); ++i)
    {
        total += (int)g_api->boardPosts(boards[i].boardId).size();
    }
    return total;
}

static void updateStatus()
{
    if (!g_status) return;
    musthub::SessionInfo s = g_api->session();
    std::string user = s.loggedIn ? s.username : "guest";
    std::string msg = "User: " + user + "    Posts: " + std::to_string(totalPostCount());
    if (!g_statusHint.empty())
    {
        msg += "    |    " + g_statusHint;
    }
    g_status->copy_label(msg.c_str());
}

static void setStatusHint(const std::string& hint)
{
    g_statusHint = hint;
    updateStatus();
}

static void setOutput(const std::string& text)
{
    setStatusHint(text);
}

static void stylePrimaryButton(Fl_Button* b)
{
    b->box(PRIMARY_BOX);
    b->down_box(PRIMARY_BOX);
    b->color(fl_rgb_color(59, 130, 246));
    b->selection_color(fl_rgb_color(47, 111, 237));
    b->labelcolor(FL_WHITE);
}

static void styleSecondaryButton(Fl_Button* b)
{
    b->box(SOFT_BTN_BOX);
    b->down_box(SOFT_BTN_DOWN);
    b->color(fl_rgb_color(248, 249, 250));
    b->selection_color(fl_rgb_color(226, 229, 233));
    b->labelcolor(fl_rgb_color(55, 65, 81));
}

static void styleNavButton(Fl_Button* b, bool selected)
{
    b->labelfont(FL_HELVETICA);
    b->labelsize(14);
    b->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);
    if (selected)
    {
        b->box(NAV_SEL_BOX);
        b->down_box(NAV_SEL_BOX);
        b->color(fl_rgb_color(232, 239, 247));
        b->labelcolor(fl_rgb_color(47, 79, 143));
    }
    else
    {
        b->box(NAV_BOX);
        b->down_box(NAV_BOX);
        b->color(fl_rgb_color(236, 238, 241));
        b->labelcolor(fl_rgb_color(75, 85, 99));
    }
}

class AvatarBox : public Fl_Box
{
public:
    AvatarBox(int x, int y, int w, int h)
        : Fl_Box(x, y, w, h), _loggedIn(false)
    {
        box(FL_NO_BOX);
    }

    void setLoggedIn(bool li, const std::string& name)
    {
        _loggedIn = li;
        _name = name;
        redraw();
    }

protected:
    void draw() override
    {
        int X = x();
        int Y = y();
        int W = w();
        int H = h();
        int cx = X + W / 2;
        int cy = Y + H / 2;

        Fl_Color bg = _loggedIn ? fl_rgb_color(37, 99, 235)
                                : fl_rgb_color(201, 206, 213);
        fl_color(bg);
        fl_pie(X, Y, W, H, 0.0, 360.0);

        if (_loggedIn)
        {
            std::string letter = "?";
            if (!_name.empty())
            {
                letter = _name.substr(0, 1);
                if (letter[0] >= 'a' && letter[0] <= 'z')
                {
                    letter[0] = static_cast<char>(letter[0] - 'a' + 'A');
                }
            }
            fl_color(FL_WHITE);
            fl_font(FL_HELVETICA_BOLD, 16);
            fl_draw(letter.c_str(), X, Y, W, H, FL_ALIGN_CENTER);
        }
        else
        {
            // guest silhouette: head + shoulders
            fl_color(FL_WHITE);
            fl_pie(cx - 5, cy - 9, 10, 10, 0.0, 360.0);
            fl_pie(cx - 9, cy + 2, 18, 18, 0.0, 180.0);
        }
    }

private:
    bool        _loggedIn;
    std::string _name;
};

static void showPanel(int idx)
{
    if (g_panelHome)   g_panelHome->hide();
    if (g_panelHot)    g_panelHot->hide();
    if (g_panelNew)    g_panelNew->hide();
    if (g_panelCenter) g_panelCenter->hide();
    if (g_panelDetail) g_panelDetail->hide();

    Fl_Group* show = g_panelHome;
    if (idx == 1)      show = g_panelHot;
    else if (idx == 2) show = g_panelNew;
    else if (idx == 3) show = g_panelCenter;
    else if (idx == 4) show = g_panelDetail;
    if (show) show->show();

    int nav = idx;
    if (idx == 4) nav = g_detailSource;

    if (g_navHome)   styleNavButton(g_navHome,   nav == 0);
    if (g_navHot)    styleNavButton(g_navHot,    nav == 1);
    if (g_navNew)    styleNavButton(g_navNew,    nav == 2);
    if (g_navCenter) styleNavButton(g_navCenter, nav == 3);

    if (g_navHome)   g_navHome->image(nav == 0 ? g_iconHomeSel : g_iconHome);
    if (g_navHot)    g_navHot->image(nav == 1 ? g_iconHotSel : g_iconHot);
    if (g_navNew)    g_navNew->image(nav == 2 ? g_iconNewSel : g_iconNew);
    if (g_navCenter) g_navCenter->image(nav == 3 ? g_iconCenterSel : g_iconCenter);
}

static void setLogoutEnabled(bool enabled)
{
    if (!g_logoutBtn) return;
    if (enabled)
    {
        g_logoutBtn->activate();
        g_logoutBtn->color(fl_rgb_color(248, 249, 250));
        g_logoutBtn->labelcolor(fl_rgb_color(55, 65, 81));
    }
    else
    {
        g_logoutBtn->deactivate();
        g_logoutBtn->color(fl_rgb_color(240, 242, 245));
        g_logoutBtn->labelcolor(fl_rgb_color(170, 175, 182));
    }
}

static void refreshAuthState()
{
    musthub::SessionInfo s = g_api->session();
    bool li = s.loggedIn;
    if (g_avatar)    g_avatar->setLoggedIn(li, s.username);
    if (g_userLabel) g_userLabel->value(li ? s.username.c_str() : "guest");
    setLogoutEnabled(li);
    updateStatus();
}

static void on_center_posts(Fl_Widget*, void*);

static void showCenterLogin()
{
    if (g_centerMain) g_centerMain->hide();
    if (g_centerReg)  g_centerReg->hide();
    if (g_centerLogin) g_centerLogin->show();
}

static void showCenterReg()
{
    if (g_centerMain)  g_centerMain->hide();
    if (g_centerLogin) g_centerLogin->hide();
    if (g_centerReg)   g_centerReg->show();
}

static void showCenterLoggedIn()
{
    if (g_centerLogin) g_centerLogin->hide();
    if (g_centerReg)   g_centerReg->hide();
    if (g_centerMain)  g_centerMain->show();

    std::string h = "Logged in as: " + g_api->session().username;
    if (g_centerHeading) g_centerHeading->copy_label(h.c_str());

    on_center_posts(nullptr, nullptr);
}

static void on_login(Fl_Widget*, void*)
{
    musthub::ApiResult r = g_api->login(g_centerUser->value(), g_centerPass->value());
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }
    g_centerUser->value("");
    g_centerPass->value("");
    refreshAuthState();
    showCenterLoggedIn();
    setStatusHint("logged in as " + g_api->session().username);
}

static void on_center_show_register(Fl_Widget*, void*)
{
    g_centerRegUser->value("");
    g_centerRegPass->value("");
    g_centerRegConfirm->value("");
    showCenterReg();
}

static void on_center_back_login(Fl_Widget*, void*)
{
    showCenterLogin();
}

static void on_reg_submit(Fl_Widget*, void*)
{
    std::string user = g_centerRegUser->value();
    std::string pass = g_centerRegPass->value();
    std::string confirm = g_centerRegConfirm->value();

    if (user.empty() || pass.empty() || confirm.empty())
    {
        fl_alert("Please fill in all fields");
        return;
    }
    if (pass != confirm)
    {
        fl_alert("Passwords do not match");
        return;
    }

    musthub::ApiResult r = g_api->registerUser(user, pass);
    if (!r.ok())
    {
        if (r.code == musthub::API_ERR_DUPLICATE)
        {
            fl_alert("Username already taken, please choose another");
        }
        else
        {
            fl_alert("%s", r.message.c_str());
        }
        return;
    }

    g_centerRegUser->value("");
    g_centerRegPass->value("");
    g_centerRegConfirm->value("");
    fl_message("registered successfully");
    showCenterLogin();
}

static void on_boards(Fl_Widget*, void*)
{
    g_postCards->clear();
    g_posts.clear();
    clearPreview();

    std::vector<musthub::BoardInfo> boards = g_api->boards();
    std::vector<CardEntry> cards;
    cards.reserve(boards.size());
    for (size_t i = 0; i < boards.size(); ++i)
    {
        cards.push_back(makeBoardCard(boards[i], (int)i + 1));
    }
    g_boardCards->setItems(cards);

    setOutput("boards reloaded");
}

static void refreshPosts(int boardId)
{
    g_postCards->clear();
    g_posts.clear();
    g_posts = g_api->boardPosts(boardId);
    clearPreview();

    std::vector<CardEntry> cards;
    cards.reserve(g_posts.size());
    for (size_t i = 0; i < g_posts.size(); ++i)
    {
        CardEntry e = makePostCard(g_posts[i]);
        if (g_posts[i].status == 1)
        {
            e.title += "   [DOWNGRADED]";
        }
        else if (g_posts[i].status == 2)
        {
            e.title += "   [FLAGGED]";
        }
        cards.push_back(e);
    }
    g_postCards->setItems(cards);
}

static void on_board_selected(Fl_Widget*, void*)
{
    int id = g_boardCards->clickedId();
    if (id <= 0)
    {
        return;
    }
    g_boardCards->setSelected(id);
    refreshPosts(id);
}

static std::string formatTime(long long ts)
{
    std::time_t t = static_cast<std::time_t>(ts);
    std::tm* lt = std::localtime(&t);
    if (lt == nullptr)
    {
        return std::to_string(ts);
    }
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
    return std::string(buf);
}

static void on_detail_back(Fl_Widget*, void*)
{
    showPanel(g_detailSource);
}

static std::string trimText(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos)
    {
        return std::string();
    }
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static void on_reply(Fl_Widget*, void*);
static void on_like(Fl_Widget*, void*);
static void on_dislike(Fl_Widget*, void*);
static void on_favourite(Fl_Widget*, void*);
static void on_report(Fl_Widget*, void*);

static void openDetail(int postId)
{
    musthub::PostInfo post;
    std::vector<musthub::ReplyInfo> replies;
    if (!g_api->postDetail(postId, post, replies))
    {
        fl_alert("post not found");
        return;
    }
    g_detailPostId = postId;

    g_detailTitle->copy_label(post.title.c_str());

    std::string meta = "Author: " + post.author + "    Posted: " + formatTime(post.createdAt);
    g_detailMeta->copy_label(meta.c_str());

    g_bodyBuf->text(post.body.c_str());

    std::vector<CardEntry> replyCards;
    replyCards.reserve(replies.size());
    for (size_t i = 0; i < replies.size(); ++i)
    {
        replyCards.push_back(makeReplyCard(replies[i]));
    }

    if (replies.empty())
    {
        g_replyCards->clear();
        g_replyCards->hide();
        g_detailEmpty->show();
    }
    else
    {
        g_replyCards->setItems(replyCards);
        g_detailEmpty->hide();
        g_replyCards->show();
    }

    std::string likeLabel = "♥ Like (" + std::to_string(post.likes) + ")";
    std::string dislikeLabel = "↓ Dislike (" + std::to_string(post.dislikes) + ")";
    g_likeBtn->copy_label(likeLabel.c_str());
    g_dislikeBtn->copy_label(dislikeLabel.c_str());
    g_favBtn->copy_label(post.favourited ? "★ Favourited" : "★ Favourite");

    g_replyInput->value("");

    setStatusHint("viewing post #" + std::to_string(postId));
    showPanel(4);
}

static void on_reply(Fl_Widget*, void*)
{
    if (!g_api->session().loggedIn)
    {
        fl_alert("please login first");
        return;
    }

    std::string body = trimText(g_replyInput->value());
    if (body.empty())
    {
        fl_alert("reply content is required");
        return;
    }

    musthub::ApiResult r = g_api->createReply(g_detailPostId, body);
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }

    g_api->saveAll();
    openDetail(g_detailPostId);
    g_replyInput->value("");
}

static void on_like(Fl_Widget*, void*)
{
    if (!g_api->session().loggedIn)
    {
        fl_alert("please login first");
        return;
    }
    musthub::ApiResult r = g_api->votePost(g_detailPostId, 1);
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }
    g_api->saveAll();
    openDetail(g_detailPostId);
}

static void on_dislike(Fl_Widget*, void*)
{
    if (!g_api->session().loggedIn)
    {
        fl_alert("please login first");
        return;
    }
    musthub::ApiResult r = g_api->votePost(g_detailPostId, -1);
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }
    g_api->saveAll();
    openDetail(g_detailPostId);
}

static void on_favourite(Fl_Widget*, void*)
{
    if (!g_api->session().loggedIn)
    {
        fl_alert("please login first");
        return;
    }
    musthub::ApiResult r = g_api->toggleFavourite(g_detailPostId);
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }
    g_api->saveAll();
    openDetail(g_detailPostId);
}

static void on_report(Fl_Widget*, void*)
{
    if (!g_api->session().loggedIn)
    {
        fl_alert("please login first");
        return;
    }
    musthub::ApiResult r = g_api->reportPost(g_detailPostId);
    if (r.ok())
    {
        g_api->saveAll();
        openDetail(g_detailPostId);
        fl_message("%s", r.message.c_str());
    }
    else
    {
        fl_alert("%s", r.message.c_str());
    }
}

static void clearPreview()
{
    g_previewPostId = 0;
    if (g_previewTitle) g_previewTitle->copy_label("");
    if (g_previewMeta)  g_previewMeta->copy_label("");
    if (g_previewBuf)   g_previewBuf->text("");
}

static void showPreview(int postId)
{
    for (size_t i = 0; i < g_posts.size(); ++i)
    {
        if (g_posts[i].postId == postId)
        {
            g_previewPostId = postId;
            g_previewTitle->copy_label(g_posts[i].title.c_str());
            std::string meta = "Author: " + g_posts[i].author + "   " + formatTime(g_posts[i].createdAt);
            g_previewMeta->copy_label(meta.c_str());
            g_previewBuf->text(g_posts[i].body.c_str());
            return;
        }
    }
}

static void on_preview_detail(Fl_Widget*, void*)
{
    if (g_previewPostId > 0)
    {
        g_detailSource = 0;
        openDetail(g_previewPostId);
    }
}

static void on_post_selected(Fl_Widget*, void*)
{
    int id = g_postCards->clickedId();
    if (id <= 0)
    {
        return;
    }
    showPreview(id);
}

static void on_submit(Fl_Widget*, void*)
{
    int idx = g_boardChoice->value();
    if (idx < 0)
    {
        fl_alert("choose a board");
        return;
    }
    int boardId = g_choiceIds[idx];

    musthub::ApiResult r = g_api->createPost(boardId, g_titleInput->value(), g_bodyInput->value());
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }
    g_api->saveAll();
    g_titleInput->value("");
    g_bodyInput->value("");
    fl_message("post created, id=%d", r.id);
    showPanel(0);
    on_boards(nullptr, nullptr);
}

static void on_new_post(Fl_Widget*, void*)
{
    showPanel(2);

    g_boardChoice->clear();
    g_choiceIds.clear();
    std::vector<musthub::BoardInfo> boards = g_api->boards();
    for (size_t i = 0; i < boards.size(); ++i)
    {
        g_boardChoice->add(boards[i].boardName.c_str());
        g_choiceIds.push_back(boards[i].boardId);
    }
    g_titleInput->value("");
    g_bodyInput->value("");

    if (g_api->session().loggedIn)
    {
        if (g_newPrompt) g_newPrompt->hide();
        if (g_newForm)   g_newForm->show();
        setStatusHint("new post form");
    }
    else
    {
        if (g_newForm)   g_newForm->hide();
        if (g_newPrompt) g_newPrompt->show();
        setStatusHint("please login first");
    }
}

static void on_go_login(Fl_Widget*, void*)
{
    showPanel(3);
    if (g_api->session().loggedIn)
    {
        showCenterLoggedIn();
    }
    else
    {
        showCenterLogin();
    }
}

static void on_logout(Fl_Widget*, void*)
{
    musthub::ApiResult r = g_api->logout();
    if (!r.ok())
    {
        fl_alert("%s", r.message.c_str());
        return;
    }
    refreshAuthState();
    showCenterLogin();
    setStatusHint("logged out");
}

static void on_hot_selected(Fl_Widget*, void*)
{
    int id = g_hotCards->clickedId();
    if (id <= 0)
    {
        return;
    }
    g_detailSource = 1;
    openDetail(id);
}

static void populateHot()
{
    g_hotPosts = g_api->hotPosts(50, -1);
    g_hotCards->clear();

    if (g_hotPosts.empty())
    {
        g_hotEmpty->show();
        setStatusHint("no hot posts yet");
        return;
    }

    g_hotEmpty->hide();
    g_hotCards->rankStyle(true);
    std::vector<CardEntry> cards;
    cards.reserve(g_hotPosts.size());
    for (size_t i = 0; i < g_hotPosts.size(); ++i)
    {
        cards.push_back(makeRankCard(g_hotPosts[i], (int)i + 1));
    }
    g_hotCards->setItems(cards);
    setStatusHint("hot posts loaded");
}

static void on_hot_posts(Fl_Widget*, void*)
{
    showPanel(1);
    populateHot();
}

static void on_nav_home(Fl_Widget*, void*)
{
    showPanel(0);
    on_boards(nullptr, nullptr);
}

static void fillCenter()
{
    g_centerCards->replyStyle(false);
    std::vector<CardEntry> cards;

    if (g_centerMode == 0)
    {
        g_myPosts = g_api->myPosts();
        cards.reserve(g_myPosts.size());
        for (size_t i = 0; i < g_myPosts.size(); ++i)
        {
            cards.push_back(makePostCard(g_myPosts[i]));
        }
    }
    else if (g_centerMode == 1)
    {
        g_myReplies = g_api->myReplies();
        cards.reserve(g_myReplies.size());
        for (size_t i = 0; i < g_myReplies.size(); ++i)
        {
            CardEntry e;
            e.id    = g_myReplies[i].postId;
            e.title = "Re: post #" + std::to_string(g_myReplies[i].postId);
            e.meta  = g_myReplies[i].author + "   " + formatTime(g_myReplies[i].createdAt);
            e.body  = summarizeText(g_myReplies[i].body, 140);
            e.stats = "Reply";
            cards.push_back(e);
        }
    }
    else
    {
        g_myFavourites = g_api->myFavourites();
        cards.reserve(g_myFavourites.size());
        for (size_t i = 0; i < g_myFavourites.size(); ++i)
        {
            cards.push_back(makePostCard(g_myFavourites[i]));
        }
    }

    g_centerCards->setItems(cards);
}

static void on_center_selected(Fl_Widget*, void*)
{
    int id = g_centerCards->clickedId();
    if (id <= 0)
    {
        return;
    }
    g_detailSource = 3;
    openDetail(id);
}

static void on_center_posts(Fl_Widget*, void*)
{
    g_centerMode = 0;
    if (g_btnMyPosts)   styleNavButton(g_btnMyPosts, true);
    if (g_btnMyReplies) styleNavButton(g_btnMyReplies, false);
    if (g_btnMyFavs)    styleNavButton(g_btnMyFavs, false);
    fillCenter();
}

static void on_center_replies(Fl_Widget*, void*)
{
    g_centerMode = 1;
    if (g_btnMyPosts)   styleNavButton(g_btnMyPosts, false);
    if (g_btnMyReplies) styleNavButton(g_btnMyReplies, true);
    if (g_btnMyFavs)    styleNavButton(g_btnMyFavs, false);
    fillCenter();
}

static void on_center_favourites(Fl_Widget*, void*)
{
    g_centerMode = 2;
    if (g_btnMyPosts)   styleNavButton(g_btnMyPosts, false);
    if (g_btnMyReplies) styleNavButton(g_btnMyReplies, false);
    if (g_btnMyFavs)    styleNavButton(g_btnMyFavs, true);
    fillCenter();
}

static void on_my_center(Fl_Widget*, void*)
{
    showPanel(3);
    if (g_api->session().loggedIn)
    {
        showCenterLoggedIn();
        setStatusHint("my center");
    }
    else
    {
        showCenterLogin();
        setStatusHint("sign in");
    }
}

static void chdirToExeDir()
{
    char path[MAX_PATH];
    DWORD n = GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (n == 0 || n >= MAX_PATH)
    {
        fl_alert("cannot locate exe directory, using current directory");
        return;
    }
    std::string dir(path);
    size_t pos = dir.find_last_of('\\');
    if (pos == std::string::npos)
    {
        fl_alert("cannot locate exe directory, using current directory");
        return;
    }
    dir.erase(pos);
    if (SetCurrentDirectoryA(dir.c_str()) == 0)
    {
        fl_alert("cannot change to exe directory, using current directory");
    }
}

static void doLayout(int W, int H)
{
    if (W < 900) W = 900;
    if (H < 600) H = 600;

    const int TOP       = 52;
    const int NAV       = 180;
    const int STATUS_H  = 28;
    const int M         = 10;

    int contentW = W - NAV;
    int contentH = H - TOP - STATUS_H;
    int right    = W - M;
    int bottom   = H - STATUS_H;

    if (g_winBg) g_winBg->resize(0, 0, W, H);

    // Top bar (right-aligned)
    if (g_avatar)    g_avatar->resize(W - 328, 8, 36, 36);
    if (g_userLabel) g_userLabel->resize(W - 284, 10, 160, 32);
    if (g_logoutBtn) g_logoutBtn->resize(W - 114, 10, 98, 32);

    // Sidebar (fixed width, content height)
    if (g_sidebarBg) g_sidebarBg->resize(0, TOP, NAV, contentH);
    if (g_navHome)   g_navHome->resize(10, 60, 160, 56);
    if (g_navHot)    g_navHot->resize(10, 124, 160, 56);
    if (g_navNew)    g_navNew->resize(10, 188, 160, 56);
    if (g_navCenter) g_navCenter->resize(10, H - 100, 160, 56);

    // Bottom status bar
    if (g_statusDivider) g_statusDivider->resize(0, H - STATUS_H, W, 1);
    if (g_status)        g_status->resize(0, H - STATUS_H + 1, W, STATUS_H - 1);

    // Panels share the right content area
    if (g_panelHome)   g_panelHome->resize(NAV, TOP, contentW, contentH);
    if (g_panelHot)    g_panelHot->resize(NAV, TOP, contentW, contentH);
    if (g_panelNew)    g_panelNew->resize(NAV, TOP, contentW, contentH);
    if (g_panelCenter) g_panelCenter->resize(NAV, TOP, contentW, contentH);
    if (g_panelDetail) g_panelDetail->resize(NAV, TOP, contentW, contentH);

    // --- Home panel: three columns, widths 25% : 35% : 40% ---
    int homeX   = 190;
    int homeW   = right - homeX - M;
    int colGap  = 12;
    int availW  = homeW - 2 * colGap;
    if (availW < 120) availW = 120;
    int col1W = availW * 25 / 100;
    int col2W = availW * 35 / 100;
    int col3W = availW - col1W - col2W;
    int col1X = homeX;
    int col2X = col1X + col1W + colGap;
    int col3X = col2X + col2W + colGap;
    int colH  = bottom - 60 - M;

    if (g_boardCards) g_boardCards->resize(col1X, 60, col1W, colH);
    if (g_postCards)    g_postCards->resize(col2X, 60, col2W, colH);

    if (g_previewCard)  g_previewCard->resize(col3X, 60, col3W, colH);
    if (g_previewTitle) g_previewTitle->resize(col3X + 12, 72, col3W - 24, 26);
    if (g_previewMeta)  g_previewMeta->resize(col3X + 12, 100, col3W - 24, 18);
    int previewBtnY = 60 + colH - 44;
    int previewBodyH = previewBtnY - 124 - 10;
    if (previewBodyH < 40) previewBodyH = 40;
    if (g_previewBody) g_previewBody->resize(col3X + 12, 124, col3W - 24, previewBodyH);
    if (g_previewBtn)  g_previewBtn->resize(col3X + 12, previewBtnY, 150, 32);

    // --- Hot panel: ranking list ---
    if (g_hotCards) g_hotCards->resize(190, 60, right - 190 - M, bottom - 60 - M);
    if (g_hotEmpty) g_hotEmpty->resize(190, 60, right - 190 - M, bottom - 60 - M);

    // --- New Post panel ---
    if (g_newForm)   g_newForm->resize(NAV, TOP, contentW, contentH);
    if (g_newPrompt) g_newPrompt->resize(NAV, TOP, contentW, contentH);
    if (g_newHeading)   g_newHeading->resize(210, 70, right - 210 - M, 28);
    if (g_newPromptMsg) g_newPromptMsg->resize(210, 170, right - 210 - M, 40);
    if (g_newPromptBtn) g_newPromptBtn->resize(210, 230, 180, 36);
    int submitY = bottom - M - 36;
    if (g_boardChoice) g_boardChoice->resize(330, 120, right - 330 - M, 32);
    if (g_titleInput)  g_titleInput->resize(330, 170, right - 330 - M, 32);
    if (g_bodyInput)   g_bodyInput->resize(330, 220, right - 330 - M, submitY - 220 - 10);
    if (g_submitBtn)   g_submitBtn->resize(330, submitY, 160, 36);

    // --- My Center panel ---
    if (g_centerLogin) g_centerLogin->resize(NAV, TOP, contentW, contentH);
    if (g_centerReg)   g_centerReg->resize(NAV, TOP, contentW, contentH);
    if (g_centerMain)  g_centerMain->resize(NAV, TOP, contentW, contentH);

    // login / register forms: narrow (~360px), horizontally centered column
    int formW  = 360;
    int inputX = NAV + (contentW - formW) / 2;

    if (g_centerHeading) g_centerHeading->resize(210, 70, right - 210 - M, 28);

    if (g_loginHeading)  g_loginHeading->resize(inputX, 80, formW, 30);
    if (g_centerUser)    g_centerUser->resize(inputX, 124, formW, 36);
    if (g_centerPass)    g_centerPass->resize(inputX, 174, formW, 36);
    if (g_loginBtn)      g_loginBtn->resize(inputX, 224, formW, 36);
    if (g_loginHint)
    {
        fl_font(FL_HELVETICA, 14);
        int hw = 0, hh = 0;
        fl_measure("Don't have an account? ", hw, hh);
        g_loginHint->resize(inputX, 274, hw, 24);
        if (g_loginRegLink) g_loginRegLink->resize(inputX + hw, 274, formW - hw, 24);
    }

    if (g_regHeading)       g_regHeading->resize(inputX, 80, formW, 30);
    if (g_centerRegUser)    g_centerRegUser->resize(inputX, 124, formW, 36);
    if (g_centerRegPass)    g_centerRegPass->resize(inputX, 174, formW, 36);
    if (g_centerRegConfirm) g_centerRegConfirm->resize(inputX, 224, formW, 36);
    if (g_regSubmitBtn)     g_regSubmitBtn->resize(inputX, 274, formW, 36);
    if (g_regBackLink)      g_regBackLink->resize(inputX, 324, formW, 24);

    // sub-tab buttons stay on one row at the top of the content area
    if (g_btnMyPosts)   g_btnMyPosts->resize(210, 110, 170, 36);
    if (g_btnMyReplies) g_btnMyReplies->resize(390, 110, 170, 36);
    if (g_btnMyFavs)    g_btnMyFavs->resize(570, 110, 170, 36);
    if (g_centerCards)  g_centerCards->resize(210, 160, right - 210 - M, bottom - 160 - M);

    // --- Detail panel ---
    int actionY   = bottom - M - 40;
    int replyY    = actionY - 10 - 48;
    int replyBtnY = replyY + 6;
    int middle    = replyY - 172;
    int bodyH     = (middle - 28) / 2;
    if (bodyH < 40) bodyH = 40;

    if (g_backBtn)     g_backBtn->resize(200, 64, 150, 32);
    if (g_detailTitle) g_detailTitle->resize(200, 104, right - 200, 34);
    if (g_detailMeta)  g_detailMeta->resize(200, 142, right - 200, 22);
    if (g_detailBody)  g_detailBody->resize(200, 172, right - 200, bodyH);

    int repliesY = 172 + bodyH + 28;
    int repliesH = replyY - 10 - repliesY;
    if (g_repliesHeading) g_repliesHeading->resize(200, 172 + bodyH + 8, right - 200, 20);
    if (g_replyCards)     g_replyCards->resize(200, repliesY, right - 200, repliesH);
    if (g_detailEmpty)    g_detailEmpty->resize(200, repliesY, right - 200, repliesH);
    if (g_replyInput)     g_replyInput->resize(200, replyY, right - 370, 48);
    if (g_replyBtn)       g_replyBtn->resize(right - 160, replyBtnY, 150, 36);

    int abW = (contentW - 40 - 30) / 4;
    if (abW < 120) abW = 120;
    if (g_likeBtn)    g_likeBtn->resize(200, actionY, abW, 40);
    if (g_dislikeBtn) g_dislikeBtn->resize(200 + abW + 10, actionY, abW, 40);
    if (g_favBtn)     g_favBtn->resize(200 + 2 * (abW + 10), actionY, abW, 40);
    if (g_reportBtn)  g_reportBtn->resize(200 + 3 * (abW + 10), actionY, abW, 40);
}

// Recursively mark a widget and all descendants damaged, so that after a
// manual relayout every moved widget is actually redrawn (FLTK 1.3 does not
// damage moved children on resize(), and a parent's FL_DAMAGE_ALL does not
// propagate into nested Fl_Group children).
static void damageAll(Fl_Widget* w)
{
    if (!w) return;
    w->damage(FL_DAMAGE_ALL);
    Fl_Group* g = w->as_group();
    if (g)
    {
        for (int i = 0; i < g->children(); ++i)
        {
            damageAll(g->child(i));
        }
    }
}

class MainWindow : public Fl_Window
{
    int _lastW, _lastH;

public:
    MainWindow(int w, int h, const char* title) : Fl_Window(w, h, title), _lastW(-1), _lastH(-1) {}

    void resize(int X, int Y, int W, int H) override
    {
        Fl_Window::resize(X, Y, W, H);
        if (W == _lastW && H == _lastH) return; // skip redundant duplicate resize (SW_MAXIMIZE fires twice)
        _lastW = W; _lastH = H;
        doLayout(W, H);
        damageAll(this);
        redraw();
    }
};

int main(int argc, char** argv)
{
    Fl::scheme("none");
    Fl::visible_focus(0);
    Fl::background(245, 246, 248);
    Fl::background2(255, 255, 255);
    Fl::foreground(40, 44, 52);

    chdirToExeDir();
    registerBoxes();

    g_iconHome      = loadIcon("home.png");
    g_iconHomeSel   = loadIcon("home_sel.png");
    g_iconHot       = loadIcon("hot.png");
    g_iconHotSel    = loadIcon("hot_sel.png");
    g_iconNew       = loadIcon("assets/icons/plus_gray.png");
    g_iconNewSel    = loadIcon("assets/icons/plus_blue.png");
    g_iconCenter    = loadIcon("assets/icons/user_gray.png");
    g_iconCenterSel = loadIcon("assets/icons/user_blue.png");

    Fl_PNG_Image* logoImg = loadIcon("logo.png");

    musthub::MustHubApi api;
    g_api = &api;
    api.loadAll();

    MainWindow win(940, 648, "MUSTHub");

    // Full-window background (bottom-most child) so the whole client area is
    // always painted with the app background color even after resize/maximize.
    g_winBg = new Fl_Box(0, 0, 940, 648);
    g_winBg->box(FL_FLAT_BOX);
    g_winBg->color(fl_rgb_color(245, 246, 248));

    // Top-left logo + title (always visible)
    if (logoImg)
    {
        Fl_Box* logoBox = new Fl_Box(14, 10, 32, 32);
        logoBox->box(FL_NO_BOX);
        logoBox->image(logoImg);
        win.icon(logoImg);
    }
    Fl_Box* logoTitle = new Fl_Box(54, 12, 180, 26, "MUSTHub");
    logoTitle->box(FL_NO_BOX);
    logoTitle->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    logoTitle->labelfont(FL_HELVETICA_BOLD);
    logoTitle->labelsize(18);
    logoTitle->labelcolor(fl_rgb_color(55, 65, 81));

    // Top bar: avatar / username / logout (always visible, right-aligned)
    g_avatar = new AvatarBox(612, 8, 36, 36);

    g_userLabel = new Fl_Output(656, 10, 160, 32);
    g_userLabel->value("guest");
    g_userLabel->box(SOFT_BTN_BOX);
    g_userLabel->color(FL_WHITE);
    g_userLabel->textcolor(fl_rgb_color(40, 44, 52));

    g_logoutBtn = new Fl_Button(826, 10, 98, 32, "Logout");
    g_logoutBtn->callback(on_logout);
    styleSecondaryButton(g_logoutBtn);

    // Left sidebar background
    g_sidebarBg = new Fl_Box(0, 52, 180, 568);
    g_sidebarBg->box(SIDEBAR_BOX);
    g_sidebarBg->color(fl_rgb_color(243, 244, 246));

    // Sidebar nav buttons (icon on top, text below)
    g_navHome   = new Fl_Button(10, 60, 160, 56, "Home");
    g_navHot    = new Fl_Button(10, 124, 160, 56, "Hot Posts");
    g_navNew    = new Fl_Button(10, 188, 160, 56, "New Post");
    g_navCenter = new Fl_Button(10, 548, 160, 56, "My Center");
    g_navHome->callback(on_nav_home);
    g_navHot->callback(on_hot_posts);
    g_navNew->callback(on_new_post);
    g_navCenter->callback(on_my_center);

    // Home panel: boards + posts
    g_panelHome = new Fl_Group(180, 52, 760, 568);
    g_panelHome->box(FL_NO_BOX);
    g_panelHome->clip_children(1);

    g_boardCards = new CardList(190, 60, 176, 250);
    g_boardCards->boardStyle(true);
    g_boardCards->callback(on_board_selected);

    g_postCards = new CardList(378, 60, 247, 250);
    g_postCards->callback(on_post_selected);

    // Third column: selected post preview
    g_previewCard = new Fl_Box(637, 60, 282, 500);
    g_previewCard->box(CARD_BOX);
    g_previewCard->color(FL_WHITE);

    g_previewTitle = new Fl_Box(649, 72, 258, 26, "");
    g_previewTitle->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    g_previewTitle->labelfont(FL_HELVETICA_BOLD);
    g_previewTitle->labelsize(16);
    g_previewTitle->labelcolor(fl_rgb_color(40, 44, 52));

    g_previewMeta = new Fl_Box(649, 100, 258, 18, "");
    g_previewMeta->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    g_previewMeta->labelsize(11);
    g_previewMeta->labelcolor(fl_rgb_color(110, 116, 128));

    g_previewBuf = new Fl_Text_Buffer();
    g_previewBody = new Fl_Text_Display(649, 124, 258, 360);
    g_previewBody->buffer(g_previewBuf);
    g_previewBody->box(FL_NO_BOX);
    g_previewBody->textcolor(fl_rgb_color(55, 65, 81));
    g_previewBody->textsize(15);

    g_previewBtn = new Fl_Button(649, 500, 150, 32, "Open Full Detail");
    g_previewBtn->callback(on_preview_detail);
    styleSecondaryButton(g_previewBtn);

    g_panelHome->end();

    // Hot panel: ranking list
    g_panelHot = new Fl_Group(180, 52, 760, 568);
    g_panelHot->box(FL_NO_BOX);
    g_panelHot->clip_children(1);

    g_hotCards = new CardList(190, 60, 730, 500);
    g_hotCards->callback(on_hot_selected);

    g_hotEmpty = new Fl_Box(190, 60, 730, 500, "(no hot posts yet)");
    g_hotEmpty->box(FL_NO_BOX);
    g_hotEmpty->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
    g_hotEmpty->labelcolor(fl_rgb_color(110, 116, 128));
    g_hotEmpty->labelsize(14);
    g_hotEmpty->hide();
    g_panelHot->end();

    g_panelHot->hide();

    // New Post panel
    g_panelNew = new Fl_Group(180, 52, 760, 568);
    g_panelNew->box(FL_NO_BOX);
    g_panelNew->clip_children(1);

    g_newForm = new Fl_Group(180, 52, 760, 568);
    g_newForm->box(FL_NO_BOX);
    {
        g_newHeading = new Fl_Box(210, 70, 500, 28, "New Post");
        g_newHeading->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_newHeading->labelfont(FL_HELVETICA_BOLD);
        g_newHeading->labelsize(18);
        g_newHeading->labelcolor(fl_rgb_color(40, 44, 52));

        g_boardChoice = new Fl_Choice(330, 120, 320, 32, "Board");
        g_titleInput  = new Fl_Input(330, 170, 320, 32, "Title");
        g_titleInput->textsize(15);
        g_bodyInput   = new Fl_Multiline_Input(330, 220, 320, 220, "Body");
        g_bodyInput->textsize(15);

        g_submitBtn = new Fl_Button(330, 460, 160, 36, "Submit");
        g_submitBtn->callback(on_submit);
        stylePrimaryButton(g_submitBtn);
    }
    g_newForm->end();

    g_newPrompt = new Fl_Group(180, 52, 760, 568);
    g_newPrompt->box(FL_NO_BOX);
    {
        g_newPromptMsg = new Fl_Box(210, 170, 520, 40, "Please login first");
        g_newPromptMsg->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_newPromptMsg->labelsize(18);
        g_newPromptMsg->labelcolor(fl_rgb_color(110, 116, 128));

        g_newPromptBtn = new Fl_Button(210, 230, 180, 36, "Go to My Center");
        g_newPromptBtn->callback(on_go_login);
        stylePrimaryButton(g_newPromptBtn);
    }
    g_newPrompt->end();

    g_panelNew->end();

    // My Center panel
    g_panelCenter = new Fl_Group(180, 52, 760, 568);
    g_panelCenter->box(FL_NO_BOX);
    g_panelCenter->clip_children(1);

    // login sub-view
    g_centerLogin = new Fl_Group(180, 52, 760, 568);
    g_centerLogin->box(FL_NO_BOX);
    {
        g_loginHeading = new Fl_Box(210, 80, 500, 30, "Sign in");
        g_loginHeading->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_loginHeading->labelfont(FL_HELVETICA_BOLD);
        g_loginHeading->labelsize(18);
        g_loginHeading->labelcolor(fl_rgb_color(40, 44, 52));

        g_centerUser = new Fl_Input(330, 140, 320, 36, "Username");
        g_centerUser->textsize(15);
        g_centerPass = new Fl_Secret_Input(330, 190, 320, 36, "Password");
        g_centerPass->textsize(15);

        g_loginBtn = new Fl_Button(330, 250, 320, 36, "Login");
        g_loginBtn->callback(on_login);
        stylePrimaryButton(g_loginBtn);

        g_loginHint = new Fl_Box(330, 305, 200, 24, "Don't have an account? ");
        g_loginHint->box(FL_NO_BOX);
        g_loginHint->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_loginHint->labelcolor(fl_rgb_color(110, 116, 128));

        g_loginRegLink = new Fl_Button(540, 305, 90, 24, "Register");
        g_loginRegLink->box(FL_NO_BOX);
        g_loginRegLink->down_box(FL_NO_BOX);
        g_loginRegLink->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_loginRegLink->labelcolor(fl_rgb_color(47, 79, 143));
        g_loginRegLink->callback(on_center_show_register);
    }
    g_centerLogin->end();

    // register sub-view
    g_centerReg = new Fl_Group(180, 52, 760, 568);
    g_centerReg->box(FL_NO_BOX);
    {
        g_regHeading = new Fl_Box(210, 80, 500, 30, "Create your account");
        g_regHeading->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_regHeading->labelfont(FL_HELVETICA_BOLD);
        g_regHeading->labelsize(18);
        g_regHeading->labelcolor(fl_rgb_color(40, 44, 52));

        g_centerRegUser    = new Fl_Input(330, 140, 320, 36, "Username");
        g_centerRegUser->textsize(15);
        g_centerRegPass    = new Fl_Secret_Input(330, 190, 320, 36, "Password");
        g_centerRegPass->textsize(15);
        g_centerRegConfirm = new Fl_Secret_Input(330, 240, 320, 36, "Confirm Password");
        g_centerRegConfirm->textsize(15);

        g_regSubmitBtn = new Fl_Button(330, 300, 320, 36, "Register");
        g_regSubmitBtn->callback(on_reg_submit);
        stylePrimaryButton(g_regSubmitBtn);

        g_regBackLink = new Fl_Button(330, 355, 320, 24, "Back to sign in");
        g_regBackLink->box(FL_NO_BOX);
        g_regBackLink->down_box(FL_NO_BOX);
        g_regBackLink->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_regBackLink->labelcolor(fl_rgb_color(47, 79, 143));
        g_regBackLink->callback(on_center_back_login);
    }
    g_centerReg->end();

    // logged-in sub-view
    g_centerMain = new Fl_Group(180, 52, 760, 568);
    g_centerMain->box(FL_NO_BOX);
    {
        g_centerHeading = new Fl_Box(210, 70, 500, 28, "Logged in as: guest");
        g_centerHeading->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        g_centerHeading->labelfont(FL_HELVETICA_BOLD);
        g_centerHeading->labelsize(16);
        g_centerHeading->labelcolor(fl_rgb_color(40, 44, 52));

        g_btnMyPosts   = new Fl_Button(210, 110, 170, 36, "My Posts");
        g_btnMyReplies = new Fl_Button(390, 110, 170, 36, "My Replies");
        g_btnMyFavs    = new Fl_Button(570, 110, 170, 36, "My Favourites");
        g_btnMyPosts->callback(on_center_posts);
        g_btnMyReplies->callback(on_center_replies);
        g_btnMyFavs->callback(on_center_favourites);

        g_centerCards = new CardList(210, 160, 700, 420);
        g_centerCards->callback(on_center_selected);
    }
    g_centerMain->end();

    g_panelCenter->end();

    // Detail panel
    g_panelDetail = new Fl_Group(180, 52, 760, 568);
    g_panelDetail->box(FL_NO_BOX);
    g_panelDetail->clip_children(1);

    g_backBtn = new Fl_Button(200, 64, 150, 32, "← Back to list");
    g_backBtn->callback(on_detail_back);
    styleSecondaryButton(g_backBtn);

    g_detailTitle = new Fl_Box(200, 104, 720, 34, "");
    g_detailTitle->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    g_detailTitle->labelfont(FL_HELVETICA_BOLD);
    g_detailTitle->labelsize(20);
    g_detailTitle->labelcolor(fl_rgb_color(40, 44, 52));

    g_detailMeta = new Fl_Box(200, 142, 720, 22, "");
    g_detailMeta->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    g_detailMeta->labelsize(13);
    g_detailMeta->labelcolor(fl_rgb_color(110, 116, 128));

    g_bodyBuf = new Fl_Text_Buffer();
    g_detailBody = new Fl_Text_Display(200, 172, 720, 140);
    g_detailBody->buffer(g_bodyBuf);
    g_detailBody->box(CARD_BOX);
    g_detailBody->color(FL_WHITE);
    g_detailBody->textcolor(fl_rgb_color(40, 44, 52));
    g_detailBody->textsize(15);

    g_repliesHeading = new Fl_Box(200, 320, 720, 20, "Replies");
    g_repliesHeading->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    g_repliesHeading->labelfont(FL_HELVETICA_BOLD);
    g_repliesHeading->labelsize(14);
    g_repliesHeading->labelcolor(fl_rgb_color(40, 44, 52));

    g_replyCards = new CardList(200, 344, 720, 96);
    g_replyCards->replyStyle(true);

    g_detailEmpty = new Fl_Box(200, 344, 720, 96, "(no replies yet)");
    g_detailEmpty->box(CARD_BOX);
    g_detailEmpty->color(FL_WHITE);
    g_detailEmpty->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
    g_detailEmpty->labelcolor(fl_rgb_color(110, 116, 128));
    g_detailEmpty->labelsize(13);
    g_detailEmpty->hide();

    g_replyInput = new Fl_Multiline_Input(200, 450, 560, 48);
    g_replyInput->textsize(15);

    g_replyBtn = new Fl_Button(770, 456, 150, 36, "✎ Reply");
    g_replyBtn->callback(on_reply);
    stylePrimaryButton(g_replyBtn);

    g_likeBtn    = new Fl_Button(200, 508, 170, 40, "♥ Like");
    g_dislikeBtn = new Fl_Button(380, 508, 170, 40, "↓ Dislike");
    g_favBtn     = new Fl_Button(560, 508, 170, 40, "★ Favourite");
    g_reportBtn  = new Fl_Button(740, 508, 170, 40, "! Report");
    g_likeBtn->callback(on_like);
    g_dislikeBtn->callback(on_dislike);
    g_favBtn->callback(on_favourite);
    g_reportBtn->callback(on_report);
    stylePrimaryButton(g_likeBtn);
    stylePrimaryButton(g_dislikeBtn);
    stylePrimaryButton(g_favBtn);
    stylePrimaryButton(g_reportBtn);

    g_panelDetail->end();

    g_panelNew->hide();
    g_panelCenter->hide();
    g_panelDetail->hide();
    g_centerReg->hide();
    g_centerMain->hide();

    // Bottom status bar
    g_statusDivider = new Fl_Box(0, 620, 940, 1);
    g_statusDivider->box(FL_FLAT_BOX);
    g_statusDivider->color(fl_rgb_color(217, 222, 229));

    g_status = new Fl_Box(0, 621, 940, 27, "");
    g_status->box(SIDEBAR_BOX);
    g_status->color(fl_rgb_color(243, 244, 246));
    g_status->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    g_status->labelsize(12);
    g_status->labelcolor(fl_rgb_color(90, 96, 105));

    win.size_range(900, 600, 0, 0);
    win.end();
    win.show();

    doLayout(win.w(), win.h());

    refreshAuthState();
    showPanel(0);
    on_boards(nullptr, nullptr);

    int rc = Fl::run();
    api.saveAll();
    return rc;
}
