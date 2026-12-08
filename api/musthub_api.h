#ifndef MUSTHUB_API_H
#define MUSTHUB_API_H

#include <string>
#include <vector>

namespace musthub
{

constexpr int API_OK = 0;
constexpr int API_ERR_INPUT = -1;
constexpr int API_ERR_NOT_LOGGED_IN = -2;
constexpr int API_ERR_NOT_FOUND = -3;
constexpr int API_ERR_BLOCKED = -4;
constexpr int API_ERR_DUPLICATE = -5;
constexpr int API_ERR_STORAGE = -6;
constexpr int API_ERR_NOT_ALLOWED = -7;
constexpr int API_ERR_AUTH = -8;
constexpr int API_ERR_LOCKED = -9;

struct ApiResult
{
    int code;
    int id;
    bool state;
    std::string message;

    ApiResult();
    ApiResult(int c, const std::string &m);
    ApiResult(int c, int i, const std::string &m);
    ApiResult(int c, bool s, const std::string &m);
    bool ok() const;
};

struct SessionInfo
{
    bool loggedIn;
    std::string username;
};

struct BoardInfo
{
    int boardId;
    std::string boardName;
    std::string description;
};

struct PostInfo
{
    int postId;
    int boardId;
    std::string author;
    std::string title;
    std::string body;
    int status;
    int likes;
    int dislikes;
    int replyCount;
    bool favourited;
    long long createdAt;
    long long lastActivityAt;
};

struct ReplyInfo
{
    int replyId;
    int postId;
    std::string author;
    std::string body;
    long long createdAt;
};

class MustHubApi
{
public:
    MustHubApi();
    ~MustHubApi();

    bool loadAll();
    bool saveAll();

    SessionInfo session() const;

    ApiResult login(const std::string &username, const std::string &password);
    ApiResult logout();
    ApiResult registerUser(const std::string &username, const std::string &password);
    ApiResult addTag(const std::string &tag);
    std::vector<std::string> myTags() const;

    std::vector<BoardInfo> boards() const;
    std::vector<PostInfo> boardPosts(int boardId) const;
    std::vector<PostInfo> latestPosts(int limit, int boardId) const;
    std::vector<PostInfo> hotPosts(int limit, int boardId) const;
    bool postDetail(int postId, PostInfo &post, std::vector<ReplyInfo> &replies) const;

    ApiResult createPost(int boardId, const std::string &title, const std::string &body);
    ApiResult createReply(int postId, const std::string &body);
    ApiResult votePost(int postId, int direction);
    ApiResult reportPost(int postId);
    ApiResult toggleFavourite(int postId);

    std::vector<PostInfo> myPosts() const;
    std::vector<ReplyInfo> myReplies() const;
    std::vector<PostInfo> myFavourites() const;

private:
    MustHubApi(const MustHubApi &);
    MustHubApi &operator=(const MustHubApi &);

    struct Impl;
    Impl *impl;
};

}

#endif
