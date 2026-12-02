#ifndef MEMBER3_H
#define MEMBER3_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include "member1.h"
#include "include/common.h"

using namespace std;

extern string currentLoginUsername;

class UserManager
{
private:
    PostReplyManager& postMgr;
    vector<User> userList;
    vector<Favourite> favouriteList;
    int nextFavouriteId;

    void writeStr(ofstream &fout, const string &s);
    string readStr(ifstream &fin);

public:
    UserManager(PostReplyManager& mgr);

    int registerUser(string username, string password);
    int login(string username, string password);
    void logout();

    int toggleFavourite(int postId);

    vector<Post> getMyPosts();
    vector<Reply> getMyReplies();
    vector<int> getMyFavouritePostIds();

    void printMyPosts();
    void printMyReplies();
    void printMyFavourites();

    void saveToFile(const string &filename);
    void loadFromFile(const string &filename);

    void runUnitTest();
};

#endif
