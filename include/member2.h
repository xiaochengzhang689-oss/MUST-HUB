#ifndef POPULARITY_MODULE_H
#define POPULARITY_MODULE_H

#include <ctime>
#include <map>
#include <string>
#include <vector>

// PostReplyManager and Post should be defined in member1's header file.
// Forward declarations are used here to avoid duplicate definitions.
struct Post;
class PostReplyManager;

// Vote types
enum VoteType
{
    NO_VOTE = 0,
    UP_VOTE = 1,
    DOWN_VOTE = -1
};

// Vote statistics
struct VoteSummary
{
    int likes = 0;
    int dislikes = 0;
};

// Hot post or latest post query result
struct HotPostResult
{
    int postId;
    int boardId;
    int authorUserId;

    std::string title;

    int likes;
    int dislikes;
    int replyCount;

    double hotScore;
    bool isDowngraded;
    std::time_t lastReplyTime;
};

class PopularityModule
{
private:
    // Reference to member1's post manager
    PostReplyManager &manager;

    // Post vote records
    //
    // First-level key: postId
    // Second-level key: userId
    // value: 1 means upvote, -1 means downvote
    std::map<int, std::map<int, int>> postVoteRecords;

    // Reply vote records
    //
    // First-level key: replyId
    // Second-level key: userId
    // value: 1 means upvote, -1 means downvote
    std::map<int, std::map<int, int>> replyVoteRecords;

    // Popularity calculation parameters
    double likeWeight = 3.0;
    double dislikeWeight = 2.0;
    double replyWeight = 2.0;

    // Time decay parameters
    double decayDays = 2.0;
    double decayPower = 0.8;

    // Check whether a user is logged in
    bool isValidUser(int userId) const;

    // Check whether a post exists
    bool isPostExist(int postId) const;

    // Check whether a reply exists and belongs to the specified post
    bool isReplyExist(int replyId, int postId) const;

    // Count upvotes and downvotes for a specified post or reply
    VoteSummary countVotes(
        const std::map<int, std::map<int, int>> &voteRecords,
        int targetId
    ) const;

    // Calculate the number of days since the last reply
    double getInactiveDays(std::time_t lastReplyTime) const;

    // Get the reply count of a specified post
    int getReplyCount(int postId) const;

    // Calculate popularity based on votes, replies, and time
    double calculateScoreByData(
        int likes,
        int dislikes,
        int replyCount,
        std::time_t lastReplyTime
    ) const;

    // Convert a Post into a leaderboard result
    HotPostResult makeResult(const Post &post) const;

public:
    explicit PopularityModule(PostReplyManager &mgr);

    // Vote on a post
    //
    // Return values:
    // -1: operation failed
    //  0: cancel the existing vote
    //  1: add a new vote or modify an existing vote
    int votePost(
        int postId,
        int userId,
        VoteType voteType
    );

    // Vote on a reply
    //
    // Return values:
    // -1: operation failed
    //  0: cancel the existing vote
    //  1: add a new vote or modify an existing vote
    int voteReply(
        int postId,
        int replyId,
        int userId,
        VoteType voteType
    );

    // Query vote statistics for a post
    VoteSummary getPostVoteSummary(int postId) const;

    // Query vote statistics for a reply
    VoteSummary getReplyVoteSummary(int replyId) const;

    // Calculate the popularity of a single post
    //
    // Return -1.0 if the post does not exist
    double calculatePostScore(int postId);

    // Get the hot posts leaderboard
    //
    // boardId == -1 means query all boards
    std::vector<HotPostResult> getHotPosts(
        int limit,
        int boardId = -1
    );

    // Get the latest posts leaderboard
    //
    // boardId == -1 means query all boards
    std::vector<HotPostResult> getLatestPosts(
        int limit,
        int boardId = -1
    );

    // Print the hot posts leaderboard
    void printHotPosts(
        int limit,
        int boardId = -1
    );

    // Print the latest posts leaderboard
    void printLatestPosts(
        int limit,
        int boardId = -1
    );

    // Print popularity information for a single post
    void printPostPopularity(int postId);

    // Get post vote records for member4 to save
    const std::map<int, std::map<int, int>> &
    getPostVoteRecords() const;

    // Get reply vote records for member4 to save
    const std::map<int, std::map<int, int>> &
    getReplyVoteRecords() const;

    // Load post vote records from a file
    void loadPostVote(
        int postId,
        int userId,
        int vote
    );

    // Load reply vote records from a file
    void loadReplyVote(
        int replyId,
        int userId,
        int vote
    );
};

#endif
