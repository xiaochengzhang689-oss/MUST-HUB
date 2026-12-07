#ifndef POST_REPLY_MANAGER_H
#define POST_REPLY_MANAGER_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include "include/common.h"

using namespace std;

class PostReplyManager
{
public:
    vector<Board> boardList;
    vector<Post> postList;
    vector<Reply> replyList;

    int nextPostId = 1;
    int nextReplyId = 1;

    const time_t DOWNGRADE_THRESHOLD = 259200;

    PostReplyManager();

    bool isBoardExist(int boardId) const;

    void refreshDowngradeAllPosts();

    void updatePostDowngradeStatus(Post &post);

    void flagPost(Post &post);

    int createPost(int boardId, string authorId, string title, string body);

    int createReply(int postId, string authorId, string body);

    vector<Post> getBoardVisiblePosts(int boardId);

    Post* getPostById(int postId);

    vector<Reply> getRepliesOfPost(int postId);

    void printBoards();

    void printBoardPosts(int boardId);

    void printPostDetail(int postId);

    void saveToFile(const string &filename);

    void loadFromFile(const string &filename);

    void runUnitTest();

private:
    void writeStr(ofstream &fout, const string &s);
    string readStr(ifstream &fin);
};

#endif
