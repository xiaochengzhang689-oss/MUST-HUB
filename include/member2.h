#ifndef POPULARITY_MODULE_H
#define POPULARITY_MODULE_H

#include <ctime>
#include <map>
#include <string>
#include <vector>
#include "include/common.h"

class PostReplyManager;

enum VoteType
{
    NO_VOTE = 0,
    UP_VOTE = 1,
    DOWN_VOTE = -1
};

struct VoteSummary
{
    int likes = 0;
    int dislikes = 0;
};

struct HotPostResult
{
    int postId;
    int boardId;
    std::string authorId;

    std::string title;

    int likes;
    int dislikes;
    int replyCount;

    double hotScore;
    PostStatus status;
    std::time_t lastActivityAt;
};

class PopularityModule
{
private:
    PostReplyManager &manager;

    std::map<int, std::map<std::string, int>> postVoteRecords;
    std::map<int, std::map<std::string, int>> replyVoteRecords;

    double likeWeight = 3.0;
    double dislikeWeight = 2.0;
    double replyWeight = 2.0;

    double decayDays = 2.0;
    double decayPower = 0.8;

    bool isValidUser(const std::string &userId) const;
    bool isPostExist(int postId) const;
    bool isReplyExist(int replyId, int postId) const;

    VoteSummary countVotes(
        const std::map<int, std::map<std::string, int>> &voteRecords,
        int targetId
    ) const;

    double getInactiveDays(std::time_t lastReplyTime) const;
    int getReplyCount(int postId) const;

    double calculateScoreByData(
        int likes,
        int dislikes,
        int replyCount,
        std::time_t lastReplyTime
    ) const;

    HotPostResult makeResult(const Post &post) const;

public:
    explicit PopularityModule(PostReplyManager &mgr);

    int votePost(
        int postId,
        const std::string &userId,
        VoteType voteType
    );

    int voteReply(
        int postId,
        int replyId,
        const std::string &userId,
        VoteType voteType
    );

    VoteSummary getPostVoteSummary(int postId) const;
    VoteSummary getReplyVoteSummary(int replyId) const;

    // Recompute each post's net vote score (likes - dislikes) and apply the
    // score-based downgrade rule (net score <= threshold -> DOWNGRADED).
    void refreshDowngradeByScore();

    double calculatePostScore(int postId);

    std::vector<HotPostResult> getHotPosts(
        int limit,
        int boardId = -1
    );

    std::vector<HotPostResult> getLatestPosts(
        int limit,
        int boardId = -1
    );

    void printHotPosts(
        int limit,
        int boardId = -1
    );

    void printLatestPosts(
        int limit,
        int boardId = -1
    );

    void printPostPopularity(int postId);

    const std::map<int, std::map<std::string, int>> &
    getPostVoteRecords() const;

    const std::map<int, std::map<std::string, int>> &
    getReplyVoteRecords() const;

    void loadPostVote(
        int postId,
        const std::string &userId,
        int vote
    );

    void loadReplyVote(
        int replyId,
        const std::string &userId,
        int vote
    );
};

#endif
