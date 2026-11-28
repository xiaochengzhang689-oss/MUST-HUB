#ifndef COMMON_H
#define COMMON_H

// -----------------------------------------------------------------------------
// MUST-HUB 共享定义（所有人共用）
// 放置在本项目 include/ 目录下，编译时通过 Makefile 的 -Iinclude 引入。
// 说明：当前各业务模块仍保留各自的结构体定义；后续统一数据模型时，
//       请避免与 member1.h / member3.h 中的同名结构体重复定义。
// -----------------------------------------------------------------------------

#include <string>
#include <vector>
#include <ctime>

enum class PostStatus {
    NORMAL,
    DOWNGRADED,
    FLAGGED
};

constexpr int REPORT_THRESHOLD = 3;
constexpr int MAX_LOGIN_FAIL = 5;
constexpr int LOCK_MINUTE = 5;

struct User {
    std::string username;
    std::string password;
    std::time_t createdAt;
    std::vector<std::string> tags;
};

struct Board {
    int boardId;
    std::string boardName;
    std::string description;
    int postCount;
    bool visibility;
};

struct Post {
    int postId;
    int boardId;
    std::string authorId;
    std::string title;
    std::string body;
    PostStatus status;
    int score;
    int replyCount;
    int reportCount;
    std::time_t createdAt;
    std::time_t lastActivityAt;
};

struct Reply {
    int replyId;
    int postId;
    std::string authorId;
    std::string body;
    std::time_t createdAt;
};

struct Vote {
    int voteId;
    int postId;
    std::string userId;
    int value;
    std::time_t votedAt;
};

struct Favourite {
    int favouriteId;
    int postId;
    std::string userId;
    std::time_t savedAt;
};

struct Report {
    int reportId;
    int postId;
    std::string reporterId;
    std::time_t createdAt;
};

#endif
