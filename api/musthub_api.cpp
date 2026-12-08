#include "musthub_api.h"

#include "../member1.h"
#include "../member2.h"
#include "../member3.h"
#include "../member4.h"

#include <ctime>

using namespace std;

namespace musthub
{

ApiResult::ApiResult() : code(API_OK), id(0), state(false)
{
}

ApiResult::ApiResult(int c, const string &m) : code(c), id(0), state(false), message(m)
{
}

ApiResult::ApiResult(int c, int i, const string &m) : code(c), id(i), state(false), message(m)
{
}

ApiResult::ApiResult(int c, bool s, const string &m) : code(c), id(0), state(s), message(m)
{
}

bool ApiResult::ok() const
{
    return code == API_OK;
}

static string trimText(const string &s)
{
    size_t a = 0;
    size_t b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\n' || s[b - 1] == '\r')) --b;
    return s.substr(a, b - a);
}

static string joinWords(const vector<string> &words)
{
    string r;
    for (size_t i = 0; i < words.size(); i++)
    {
        if (i > 0)
        {
            r += ", ";
        }
        r += words[i];
    }
    return r;
}

struct MustHubApi::Impl
{
    PostReplyManager posts;
    PopularityModule popularity;
    UserManager users;
    SensitiveWordFilter filter;
    ReportManager reports;
    ContentSecurity security;

    Impl()
        : posts(),
          popularity(posts),
          users(posts),
          filter(),
          reports(REPORT_THRESHOLD),
          security(filter, reports, &posts)
    {
    }

    const Post *findPost(int postId) const
    {
        for (size_t i = 0; i < posts.postList.size(); i++)
        {
            if (posts.postList[i].postId == postId)
            {
                return &posts.postList[i];
            }
        }
        return nullptr;
    }

    PostInfo makeInfo(const Post &p)
    {
        PostInfo info;
        info.postId = p.postId;
        info.boardId = p.boardId;
        info.author = p.authorId;
        info.title = p.title;
        info.body = p.body;
        info.status = static_cast<int>(p.status);
        VoteSummary votes = popularity.getPostVoteSummary(p.postId);
        info.likes = votes.likes;
        info.dislikes = votes.dislikes;
        info.replyCount = countReplies(p.postId);
        info.favourited = users.isMyFavourite(p.postId);
        info.createdAt = (long long)p.createdAt;
        info.lastActivityAt = (long long)p.lastActivityAt;
        return info;
    }

    int countReplies(int postId) const
    {
        int count = 0;
        for (size_t i = 0; i < posts.replyList.size(); i++)
        {
            if (posts.replyList[i].postId == postId)
            {
                count++;
            }
        }
        return count;
    }
};

MustHubApi::MustHubApi() : impl(new Impl())
{
}

MustHubApi::~MustHubApi()
{
    saveAll();
    delete impl;
}

bool MustHubApi::loadAll()
{
    impl->posts.loadFromFile("member1_data.txt");
    impl->users.loadFromFile("member3_data.txt");
    impl->reports.loadFromFile("reports.csv");

    impl->filter.addWord("idiot");
    impl->filter.addWord("badschool");
    impl->filter.addWord("cheat");
    impl->filter.addWord("ghostwrite");
    impl->filter.addWord("gambling");
    impl->filter.addWord("cheathack");
    impl->filter.addWord("fuck");
    impl->filter.addWord("shit");
    impl->filter.addWord("wechattransfer");
    impl->filter.loadFromFile("sensitive_words.txt");
    return true;
}

bool MustHubApi::saveAll()
{
    impl->posts.saveToFile("member1_data.txt");
    impl->users.saveToFile("member3_data.txt");
    impl->reports.saveToFile("reports.csv");
    return true;
}

SessionInfo MustHubApi::session() const
{
    SessionInfo info;
    info.loggedIn = isUserLoggedIn();
    info.username = getCurrentUsername();
    return info;
}

ApiResult MustHubApi::login(const string &username, const string &password)
{
    if (trimText(username).empty() || trimText(password).empty())
    {
        return ApiResult(API_ERR_INPUT, "username and password are required");
    }
    int r = impl->users.login(username, password);
    if (r == LOGIN_OK)
    {
        return ApiResult(API_OK, "welcome, " + getCurrentUsername());
    }
    if (r == LOGIN_LOCKED)
    {
        return ApiResult(API_ERR_LOCKED, "account is locked, try again later");
    }
    if (r == LOGIN_ALREADY)
    {
        return ApiResult(API_ERR_NOT_ALLOWED, "already logged in as " + getCurrentUsername());
    }
    if (r == LOGIN_EMPTY)
    {
        return ApiResult(API_ERR_INPUT, "username and password are required");
    }
    return ApiResult(API_ERR_AUTH, "wrong username or password");
}

ApiResult MustHubApi::logout()
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_ALLOWED, "no user is logged in");
    }
    string name = getCurrentUsername();
    impl->users.logout();
    return ApiResult(API_OK, "bye, " + name);
}

ApiResult MustHubApi::registerUser(const string &username, const string &password)
{
    if (trimText(username).empty())
    {
        return ApiResult(API_ERR_INPUT, "username is required");
    }
    if (trimText(password).empty())
    {
        return ApiResult(API_ERR_INPUT, "password is required");
    }
    int r = impl->users.registerUser(username, password);
    if (r > 0)
    {
        return ApiResult(API_OK, "user registered");
    }
    return ApiResult(API_ERR_DUPLICATE, "username already exists");
}

ApiResult MustHubApi::addTag(const string &tag)
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_LOGGED_IN, "please login first");
    }
    int r = impl->users.addTag(tag);
    if (r > 0)
    {
        return ApiResult(API_OK, "tag added");
    }
    if (r == 0)
    {
        return ApiResult(API_ERR_DUPLICATE, "tag already exists");
    }
    return ApiResult(API_ERR_INPUT, "tag is required");
}

vector<string> MustHubApi::myTags() const
{
    return impl->users.getMyTags();
}

vector<BoardInfo> MustHubApi::boards() const
{
    vector<BoardInfo> result;
    for (size_t i = 0; i < impl->posts.boardList.size(); i++)
    {
        BoardInfo info;
        info.boardId = impl->posts.boardList[i].boardId;
        info.boardName = impl->posts.boardList[i].boardName;
        info.description = impl->posts.boardList[i].description;
        result.push_back(info);
    }
    return result;
}

vector<PostInfo> MustHubApi::boardPosts(int boardId) const
{
    vector<PostInfo> result;
    vector<Post> posts = impl->posts.getBoardVisiblePosts(boardId);
    for (size_t i = 0; i < posts.size(); i++)
    {
        result.push_back(impl->makeInfo(posts[i]));
    }
    return result;
}

vector<PostInfo> MustHubApi::latestPosts(int limit, int boardId) const
{
    vector<PostInfo> result;
    vector<HotPostResult> list = impl->popularity.getLatestPosts(limit, boardId);
    for (size_t i = 0; i < list.size(); i++)
    {
        const Post *p = impl->findPost(list[i].postId);
        if (p != nullptr)
        {
            result.push_back(impl->makeInfo(*p));
        }
    }
    return result;
}

vector<PostInfo> MustHubApi::hotPosts(int limit, int boardId) const
{
    vector<PostInfo> result;
    vector<HotPostResult> list = impl->popularity.getHotPosts(limit, boardId);
    for (size_t i = 0; i < list.size(); i++)
    {
        const Post *p = impl->findPost(list[i].postId);
        if (p != nullptr)
        {
            result.push_back(impl->makeInfo(*p));
        }
    }
    return result;
}

bool MustHubApi::postDetail(int postId, PostInfo &post, vector<ReplyInfo> &replies) const
{
    Post *p = impl->posts.getPostById(postId);
    if (p == nullptr)
    {
        return false;
    }
    post = impl->makeInfo(*p);
    replies.clear();
    vector<Reply> list = impl->posts.getRepliesOfPost(postId);
    for (size_t i = 0; i < list.size(); i++)
    {
        ReplyInfo info;
        info.replyId = list[i].replyId;
        info.postId = list[i].postId;
        info.author = list[i].authorId;
        info.body = list[i].body;
        info.createdAt = (long long)list[i].createdAt;
        replies.push_back(info);
    }
    return true;
}

ApiResult MustHubApi::createPost(int boardId, const string &title, const string &body)
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_LOGGED_IN, "please login first");
    }
    if (trimText(title).empty() || trimText(body).empty())
    {
        return ApiResult(API_ERR_INPUT, "title and body are required");
    }
    CheckResult check = impl->security.checkPost(title, body);
    if (!check.allowed)
    {
        return ApiResult(API_ERR_BLOCKED, "content blocked: " + joinWords(check.matchedWords));
    }
    int id = impl->posts.createPost(boardId, getCurrentUsername(), title, body);
    if (id <= 0)
    {
        return ApiResult(API_ERR_NOT_FOUND, "board does not exist");
    }
    return ApiResult(API_OK, id, "post created");
}

ApiResult MustHubApi::createReply(int postId, const string &body)
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_LOGGED_IN, "please login first");
    }
    if (trimText(body).empty())
    {
        return ApiResult(API_ERR_INPUT, "reply content is required");
    }
    CheckResult check = impl->security.checkReply(body);
    if (!check.allowed)
    {
        return ApiResult(API_ERR_BLOCKED, "content blocked: " + joinWords(check.matchedWords));
    }
    int id = impl->posts.createReply(postId, getCurrentUsername(), body);
    if (id <= 0)
    {
        return ApiResult(API_ERR_NOT_FOUND, "post does not exist");
    }
    return ApiResult(API_OK, id, "reply created");
}

ApiResult MustHubApi::votePost(int postId, int direction)
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_LOGGED_IN, "please login first");
    }
    if (direction != 1 && direction != -1)
    {
        return ApiResult(API_ERR_INPUT, "direction must be 1 or -1");
    }
    int r = impl->popularity.votePost(postId, getCurrentUsername(),
                                      direction == 1 ? UP_VOTE : DOWN_VOTE);
    if (r < 0)
    {
        return ApiResult(API_ERR_NOT_FOUND, "post does not exist");
    }
    if (r == 0)
    {
        return ApiResult(API_OK, false, "vote cancelled");
    }
    return ApiResult(API_OK, true, "vote recorded");
}

ApiResult MustHubApi::reportPost(int postId)
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_LOGGED_IN, "please login first");
    }
    ReportStatus status = impl->security.reportPostAsCurrentUser(postId);
    if (status == ReportStatus::DUPLICATE)
    {
        return ApiResult(API_ERR_DUPLICATE, "you have already reported this post");
    }
    if (status != ReportStatus::SUCCESS)
    {
        return ApiResult(API_ERR_NOT_FOUND, "post does not exist");
    }
    int count = impl->reports.getReportCount(postId);
    bool marked = impl->security.isPostMarked(postId);
    string message = "report recorded, ";
    message += to_string(count);
    message += " reports";
    if (marked)
    {
        message += ", post flagged";
    }
    return ApiResult(API_OK, marked, message);
}

ApiResult MustHubApi::toggleFavourite(int postId)
{
    if (!isUserLoggedIn())
    {
        return ApiResult(API_ERR_NOT_LOGGED_IN, "please login first");
    }
    int r = impl->users.toggleFavourite(postId);
    if (r < 0)
    {
        return ApiResult(API_ERR_NOT_FOUND, "post does not exist");
    }
    if (r == FAVOURITE_ADDED)
    {
        return ApiResult(API_OK, true, "post added to favourites");
    }
    return ApiResult(API_OK, false, "post removed from favourites");
}

vector<PostInfo> MustHubApi::myPosts() const
{
    vector<PostInfo> result;
    vector<Post> list = impl->users.getMyPosts();
    for (size_t i = 0; i < list.size(); i++)
    {
        result.push_back(impl->makeInfo(list[i]));
    }
    return result;
}

vector<ReplyInfo> MustHubApi::myReplies() const
{
    vector<ReplyInfo> result;
    vector<Reply> list = impl->users.getMyReplies();
    for (size_t i = 0; i < list.size(); i++)
    {
        ReplyInfo info;
        info.replyId = list[i].replyId;
        info.postId = list[i].postId;
        info.author = list[i].authorId;
        info.body = list[i].body;
        info.createdAt = (long long)list[i].createdAt;
        result.push_back(info);
    }
    return result;
}

vector<PostInfo> MustHubApi::myFavourites() const
{
    vector<PostInfo> result;
    vector<int> ids = impl->users.getMyFavouritePostIds();
    for (size_t i = 0; i < ids.size(); i++)
    {
        const Post *p = impl->findPost(ids[i]);
        if (p != nullptr)
        {
            result.push_back(impl->makeInfo(*p));
        }
    }
    return result;
}

}
