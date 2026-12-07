#ifndef MEMBER3_H
#define MEMBER3_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include <map>
#include "member1.h"
#include "include/common.h"

using namespace std;

extern string currentLoginUsername;

bool isUserLoggedIn();
string getCurrentUsername();

constexpr int LOGIN_OK = 1;
constexpr int LOGIN_FAILED = -1;
constexpr int LOGIN_EMPTY = -2;
constexpr int LOGIN_LOCKED = -3;
constexpr int LOGIN_ALREADY = -4;

constexpr int FAVOURITE_ADDED = 1;
constexpr int FAVOURITE_REMOVED = 0;

struct LoginAttempt
{
    int failCount;
    time_t lockUntil;

    LoginAttempt() : failCount(0), lockUntil(0) {}
};

class UserManager
{
private:
    PostReplyManager& postMgr;
    vector<User> userList;
    vector<Favourite> favouriteList;
    int nextFavouriteId;
    map<string, LoginAttempt> loginAttempts;

    void writeStr(ofstream &fout, const string &s);
    string readStr(ifstream &fin);

    User* findUser(const string &username);
    bool isLocked(const string &username);
    void recordLoginFail(const string &username);
    void clearLoginFail(const string &username);

public:
    UserManager(PostReplyManager& mgr);

    int registerUser(string username, string password);
    int login(string username, string password);
    void logout();

    bool isLoggedIn() const;
    string getLoggedUser() const;
    int getLockRemainSeconds(const string &username);

    int addTag(const string &tag);
    vector<string> getMyTags();
    void printMyProfile();

    int toggleFavourite(int postId);
    bool isMyFavourite(int postId);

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
