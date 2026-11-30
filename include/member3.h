#ifndef MEMBER3_H
#define MEMBER3_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include "member1.h"

using namespace std;

// Global login session variable: defined only in member3.cpp and referenced by other modules via extern
extern int currentLoginUserId;

// User struct
struct User
{
    int userId;
    string username;
    string password;
    time_t createTime;
    User(int uid, string un, string pw);
};

// Collection struct: multi-user version with a unique userId+postId constraint
struct Collection
{
    int collectionId;
    int userId;
    int postId;
    time_t collectTime;
    Collection(int cid, int uid, int pid);
};

class UserManager
{
private:
    PostReplyManager& postMgr;  // Reference to member1's post manager for shared data access
    vector<User> userList;
    vector<Collection> collectionList;
    int nextUserId;
    int nextCollectionId;

    void writeStr(ofstream &fout, const string &s);
    string readStr(ifstream &fin);

public:
    UserManager(PostReplyManager& mgr);

    // Register: returns userId on success, -1 on failure
    int registerUser(string username, string password);

    // Login: sets the global currentLoginUserId and returns userId on success, -1 on failure
    int login(string username, string password);

    // Log out
    void logout();

    // Toggle collection status: remove if already collected, add if not; returns 1 on success, -1 on failure
    int toggleCollection(int postId);

    // Get all posts of the current user
    vector<Post> getMyPosts();

    // Get all replies of the current user
    vector<Reply> getMyReplies();

    // Get IDs of all posts collected by the current user
    vector<int> getMyCollectionPostIds();

    void printMyPosts();
    void printMyReplies();
    void printMyCollections();

    // Persistence: format fully matches member1's length-prefixed serialization
    void saveToFile(const string &filename);
    void loadFromFile(const string &filename);

    // Module unit tests
    void runUnitTest();
};

#endif
