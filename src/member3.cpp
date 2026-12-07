#include "member3.h"
#include <sstream>
#include <cstdio>

string currentLoginUsername = "";

static const size_t MAX_SAVE_RECORDS = 100000;

bool isUserLoggedIn()
{
    return !currentLoginUsername.empty();
}

string getCurrentUsername()
{
    return currentLoginUsername;
}

static string trimText(const string &s)
{
    size_t a = 0;
    size_t b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\n' || s[b - 1] == '\r')) --b;
    return s.substr(a, b - a);
}

static bool isBlankText(const string &s)
{
    return trimText(s).empty();
}

static string formatTime(time_t t)
{
    tm *lt = localtime(&t);
    if (lt == nullptr)
    {
        return "-";
    }
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
    return string(buf);
}

static string statusText(PostStatus s)
{
    if (s == PostStatus::DOWNGRADED)
    {
        return "DOWNGRADED";
    }
    if (s == PostStatus::FLAGGED)
    {
        return "FLAGGED";
    }
    return "NORMAL";
}

void UserManager::writeStr(ofstream &fout, const string &s)
{
    fout << s.size() << "\n" << s << "\n";
}

string UserManager::readStr(ifstream &fin)
{
    string lenLine;
    if (!getline(fin, lenLine))
    {
        return "";
    }
    if (!lenLine.empty() && lenLine[lenLine.size() - 1] == '\r')
    {
        lenLine.erase(lenLine.size() - 1);
    }
    if (lenLine.empty() || lenLine.size() > 9)
    {
        return "";
    }
    for (size_t i = 0; i < lenLine.size(); i++)
    {
        if (lenLine[i] < '0' || lenLine[i] > '9')
        {
            return "";
        }
    }
    size_t len = 0;
    for (size_t i = 0; i < lenLine.size(); i++)
    {
        len = len * 10 + (size_t)(lenLine[i] - '0');
    }
    if (len > 1000000)
    {
        return "";
    }
    string s(len, '\0');
    fin.read(&s[0], (streamsize)len);
    if ((size_t)fin.gcount() != len)
    {
        return "";
    }
    char c = '\0';
    if (fin.get(c))
    {
        if (c == '\r' && fin.peek() == '\n')
        {
            fin.get();
        }
    }
    return s;
}

UserManager::UserManager(PostReplyManager& mgr) : postMgr(mgr), nextFavouriteId(1)
{
}

User* UserManager::findUser(const string &username)
{
    for (size_t i = 0; i < userList.size(); i++)
    {
        if (userList[i].username == username)
        {
            return &userList[i];
        }
    }
    return nullptr;
}

bool UserManager::isLocked(const string &username)
{
    map<string, LoginAttempt>::iterator it = loginAttempts.find(username);
    if (it == loginAttempts.end())
    {
        return false;
    }
    if (it->second.lockUntil == 0)
    {
        return false;
    }
    time_t now = time(nullptr);
    if (now >= it->second.lockUntil)
    {
        it->second.lockUntil = 0;
        it->second.failCount = 0;
        return false;
    }
    return true;
}

void UserManager::recordLoginFail(const string &username)
{
    LoginAttempt &a = loginAttempts[username];
    a.failCount++;
    if (a.failCount >= MAX_LOGIN_FAIL)
    {
        a.lockUntil = time(nullptr) + (time_t)LOCK_MINUTE * 60;
    }
}

void UserManager::clearLoginFail(const string &username)
{
    loginAttempts.erase(username);
}

int UserManager::getLockRemainSeconds(const string &username)
{
    map<string, LoginAttempt>::iterator it = loginAttempts.find(username);
    if (it == loginAttempts.end() || it->second.lockUntil == 0)
    {
        return 0;
    }
    time_t now = time(nullptr);
    if (now >= it->second.lockUntil)
    {
        return 0;
    }
    return (int)(it->second.lockUntil - now);
}

int UserManager::registerUser(string username, string password)
{
    username = trimText(username);

    if (username.empty())
    {
        cout << "[ERROR] Username cannot be empty.\n";
        return -1;
    }
    if (isBlankText(password))
    {
        cout << "[ERROR] Password cannot be empty.\n";
        return -1;
    }
    if (findUser(username) != nullptr)
    {
        cout << "[ERROR] Username already exists.\n";
        return -1;
    }

    User u;
    u.username = username;
    u.password = password;
    u.createdAt = time(nullptr);
    userList.push_back(u);
    cout << "[INFO] User registered: " << username << "\n";
    return 1;
}

int UserManager::login(string username, string password)
{
    username = trimText(username);

    if (username.empty() || isBlankText(password))
    {
        cout << "[ERROR] Username and password cannot be empty.\n";
        return LOGIN_EMPTY;
    }

    if (isUserLoggedIn())
    {
        cout << "[ERROR] Already logged in as " << currentLoginUsername
             << ". Please logout first.\n";
        return LOGIN_ALREADY;
    }

    if (isLocked(username))
    {
        cout << "[ERROR] Account is locked. Try again in "
             << getLockRemainSeconds(username) << " seconds.\n";
        return LOGIN_LOCKED;
    }

    User *u = findUser(username);
    if (u == nullptr || u->password != password)
    {
        recordLoginFail(username);
        if (isLocked(username))
        {
            cout << "[ERROR] Invalid username or password. Account locked for "
                 << LOCK_MINUTE << " minutes.\n";
        }
        else
        {
            int remaining = MAX_LOGIN_FAIL - loginAttempts[username].failCount;
            cout << "[ERROR] Invalid username or password. Remaining attempts: "
                 << remaining << "\n";
        }
        return LOGIN_FAILED;
    }

    clearLoginFail(username);
    currentLoginUsername = u->username;
    cout << "[INFO] Welcome, " << u->username << "\n";
    return LOGIN_OK;
}

void UserManager::logout()
{
    if (!isUserLoggedIn())
    {
        cout << "[INFO] No user is logged in.\n";
        return;
    }
    string name = currentLoginUsername;
    currentLoginUsername = "";
    cout << "[INFO] User " << name << " logged out.\n";
}

bool UserManager::isLoggedIn() const
{
    return !currentLoginUsername.empty();
}

string UserManager::getLoggedUser() const
{
    return currentLoginUsername;
}

int UserManager::addTag(const string &tag)
{
    if (!isUserLoggedIn())
    {
        cout << "[ERROR] Please login first.\n";
        return -1;
    }

    string t = trimText(tag);
    if (t.empty())
    {
        cout << "[ERROR] Tag cannot be empty.\n";
        return -1;
    }

    User *u = findUser(currentLoginUsername);
    if (u == nullptr)
    {
        cout << "[ERROR] Current user not found.\n";
        return -1;
    }

    for (size_t i = 0; i < u->tags.size(); i++)
    {
        if (u->tags[i] == t)
        {
            cout << "[INFO] Tag already exists: " << t << "\n";
            return 0;
        }
    }

    u->tags.push_back(t);
    cout << "[INFO] Tag added: " << t << "\n";
    return 1;
}

vector<string> UserManager::getMyTags()
{
    vector<string> res;
    if (!isUserLoggedIn())
    {
        return res;
    }
    User *u = findUser(currentLoginUsername);
    if (u == nullptr)
    {
        return res;
    }
    return u->tags;
}

void UserManager::printMyProfile()
{
    if (!isUserLoggedIn())
    {
        cout << "[ERROR] Please login first.\n";
        return;
    }

    User *u = findUser(currentLoginUsername);
    if (u == nullptr)
    {
        cout << "[ERROR] Current user not found.\n";
        return;
    }

    cout << "\n===== My Profile =====\n";
    cout << "Username      : " << u->username << "\n";
    cout << "Registered at : " << formatTime(u->createdAt) << "\n";
    cout << "Tags          : ";
    if (u->tags.empty())
    {
        cout << "(none)";
    }
    else
    {
        for (size_t i = 0; i < u->tags.size(); i++)
        {
            if (i > 0)
            {
                cout << ", ";
            }
            cout << u->tags[i];
        }
    }
    cout << "\n";
    cout << "My Posts      : " << getMyPosts().size() << "\n";
    cout << "My Replies    : " << getMyReplies().size() << "\n";
    cout << "My Favourites : " << getMyFavouritePostIds().size() << "\n";
}

int UserManager::toggleFavourite(int postId)
{
    if (!isUserLoggedIn())
    {
        cout << "[ERROR] Please login first.\n";
        return -1;
    }

    if (postMgr.getPostById(postId) == nullptr)
    {
        cout << "[ERROR] Post does not exist.\n";
        return -1;
    }

    for (size_t i = 0; i < favouriteList.size(); i++)
    {
        if (favouriteList[i].userId == currentLoginUsername &&
            favouriteList[i].postId == postId)
        {
            favouriteList.erase(favouriteList.begin() + i);
            cout << "[INFO] Post " << postId << " removed from favourites.\n";
            return FAVOURITE_REMOVED;
        }
    }

    Favourite f;
    f.favouriteId = nextFavouriteId;
    f.postId = postId;
    f.userId = currentLoginUsername;
    f.savedAt = time(nullptr);
    favouriteList.push_back(f);
    nextFavouriteId++;
    cout << "[INFO] Post " << postId << " added to favourites.\n";
    return FAVOURITE_ADDED;
}

bool UserManager::isMyFavourite(int postId)
{
    if (!isUserLoggedIn())
    {
        return false;
    }
    for (size_t i = 0; i < favouriteList.size(); i++)
    {
        if (favouriteList[i].userId == currentLoginUsername &&
            favouriteList[i].postId == postId)
        {
            return true;
        }
    }
    return false;
}

vector<Post> UserManager::getMyPosts()
{
    vector<Post> res;
    if (!isUserLoggedIn())
    {
        return res;
    }

    postMgr.refreshDowngradeAllPosts();

    for (size_t i = 0; i < postMgr.postList.size(); i++)
    {
        if (postMgr.postList[i].authorId == currentLoginUsername)
        {
            res.push_back(postMgr.postList[i]);
        }
    }
    return res;
}

vector<Reply> UserManager::getMyReplies()
{
    vector<Reply> res;
    if (!isUserLoggedIn())
    {
        return res;
    }

    for (size_t i = 0; i < postMgr.replyList.size(); i++)
    {
        if (postMgr.replyList[i].authorId == currentLoginUsername)
        {
            res.push_back(postMgr.replyList[i]);
        }
    }
    return res;
}

vector<int> UserManager::getMyFavouritePostIds()
{
    vector<int> res;
    if (!isUserLoggedIn())
    {
        return res;
    }

    for (size_t i = 0; i < favouriteList.size(); i++)
    {
        if (favouriteList[i].userId == currentLoginUsername)
        {
            res.push_back(favouriteList[i].postId);
        }
    }
    return res;
}

void UserManager::printMyPosts()
{
    if (!isUserLoggedIn())
    {
        cout << "[ERROR] Please login first.\n";
        return;
    }

    vector<Post> posts = getMyPosts();
    cout << "\n--- My Posts ---\n";
    if (posts.empty())
    {
        cout << "No posts found\n";
        return;
    }
    for (size_t i = 0; i < posts.size(); i++)
    {
        cout << "postId:" << posts[i].postId
             << "|Title:" << posts[i].title
             << "|Status:" << statusText(posts[i].status) << "\n";
    }
}

void UserManager::printMyReplies()
{
    if (!isUserLoggedIn())
    {
        cout << "[ERROR] Please login first.\n";
        return;
    }

    vector<Reply> replies = getMyReplies();
    cout << "\n--- My Replies ---\n";
    if (replies.empty())
    {
        cout << "No replies found\n";
        return;
    }
    for (size_t i = 0; i < replies.size(); i++)
    {
        cout << "replyId:" << replies[i].replyId
             << "|postId:" << replies[i].postId
             << "|Content:" << replies[i].body << "\n";
    }
}

void UserManager::printMyFavourites()
{
    if (!isUserLoggedIn())
    {
        cout << "[ERROR] Please login first.\n";
        return;
    }

    vector<int> ids = getMyFavouritePostIds();
    cout << "\n--- My Favourites ---\n";
    if (ids.empty())
    {
        cout << "No favourites found\n";
        return;
    }
    for (size_t i = 0; i < ids.size(); i++)
    {
        Post *p = postMgr.getPostById(ids[i]);
        if (p != nullptr)
        {
            cout << "postId:" << p->postId << "|Title:" << p->title << "\n";
        }
        else
        {
            cout << "postId:" << ids[i] << "|Title:(post removed)\n";
        }
    }
}

void UserManager::saveToFile(const string &filename)
{
    ofstream fout(filename);
    if (!fout)
    {
        cout << "[WARN] Cannot open file to save: " << filename << "\n";
        return;
    }

    fout << userList.size() << "\n";
    for (size_t i = 0; i < userList.size(); i++)
    {
        writeStr(fout, userList[i].username);
        writeStr(fout, userList[i].password);
        fout << (long long)userList[i].createdAt << "\n";
        fout << userList[i].tags.size() << "\n";
        for (size_t j = 0; j < userList[i].tags.size(); j++)
        {
            writeStr(fout, userList[i].tags[j]);
        }
    }

    fout << favouriteList.size() << "\n";
    for (size_t i = 0; i < favouriteList.size(); i++)
    {
        fout << favouriteList[i].favouriteId << "\n";
        writeStr(fout, favouriteList[i].userId);
        fout << favouriteList[i].postId << "\n";
        fout << (long long)favouriteList[i].savedAt << "\n";
    }

    fout << nextFavouriteId << "\n";

    fout.close();
    cout << "[INFO] Data saved to " << filename << "\n";
}

void UserManager::loadFromFile(const string &filename)
{
    ifstream fin(filename, ios::binary);
    if (!fin)
    {
        cout << "[INFO] No save file found, starting fresh.\n";
        return;
    }

    vector<User> newUsers;
    vector<Favourite> newFavourites;
    int newNextFavouriteId = 1;
    bool ok = true;

    size_t userCount = 0;
    if (!(fin >> userCount) || userCount > MAX_SAVE_RECORDS)
    {
        ok = false;
    }
    fin.ignore(10000, '\n');

    for (size_t i = 0; ok && i < userCount; i++)
    {
        User u;
        u.username = readStr(fin);
        u.password = readStr(fin);
        long long createdAt = 0;
        size_t tagCount = 0;
        if (u.username.empty() || !(fin >> createdAt))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        if (!(fin >> tagCount) || tagCount > MAX_SAVE_RECORDS)
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        u.createdAt = (time_t)createdAt;
        for (size_t j = 0; ok && j < tagCount; j++)
        {
            string t = readStr(fin);
            if (t.empty())
            {
                ok = false;
                break;
            }
            u.tags.push_back(t);
        }
        if (ok)
        {
            newUsers.push_back(u);
        }
    }

    size_t favCount = 0;
    if (ok && !(fin >> favCount))
    {
        ok = false;
    }
    if (ok && favCount > MAX_SAVE_RECORDS)
    {
        ok = false;
    }
    fin.ignore(10000, '\n');

    for (size_t i = 0; ok && i < favCount; i++)
    {
        Favourite f;
        f.favouriteId = 0;
        if (!(fin >> f.favouriteId))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        f.userId = readStr(fin);
        long long savedAt = 0;
        if (f.userId.empty() || !(fin >> f.postId) || !(fin >> savedAt))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        f.savedAt = (time_t)savedAt;
        newFavourites.push_back(f);
    }

    if (ok && !(fin >> newNextFavouriteId))
    {
        ok = false;
    }

    fin.close();

    if (!ok)
    {
        string backup = filename + ".bad";
        remove(backup.c_str());
        if (rename(filename.c_str(), backup.c_str()) == 0)
        {
            cout << "[WARN] Data file is corrupted, kept a copy at " << backup << "\n";
        }
        else
        {
            cout << "[WARN] Data file is corrupted, load aborted: " << filename << "\n";
        }
        return;
    }

    userList = newUsers;
    favouriteList = newFavourites;
    nextFavouriteId = newNextFavouriteId;
    if (nextFavouriteId <= 0)
    {
        nextFavouriteId = 1;
    }
    cout << "[INFO] Data loaded from " << filename
         << " (users: " << userList.size()
         << ", favourites: " << favouriteList.size() << ")\n";
}

class TestSilencer
{
public:
    TestSilencer() : old(cout.rdbuf())
    {
        cout.rdbuf(sink.rdbuf());
    }

    string stop()
    {
        if (old != nullptr)
        {
            cout.rdbuf(old);
            old = nullptr;
        }
        return sink.str();
    }

    ~TestSilencer()
    {
        if (old != nullptr)
        {
            cout.rdbuf(old);
        }
    }

private:
    ostringstream sink;
    streambuf *old;
};

void UserManager::runUnitTest()
{
    cout << "\n======[Unit Test Start] Member3 Module ======\n";

    string savedLogin = currentLoginUsername;
    currentLoginUsername = "";

    vector<string> log;
    int passed = 0;
    int failed = 0;

    UserManager t(postMgr);

    auto check = [&](const string &name, bool ok)
    {
        log.push_back(string(ok ? "[PASS] " : "[FAIL] ") + name);
        if (ok)
        {
            passed++;
        }
        else
        {
            failed++;
        }
    };

    string captured;
    {
        TestSilencer quiet;

        check("T01 register normal user", t.registerUser("alice", "pw123456") == 1);
        check("T02 duplicate username rejected", t.registerUser("alice", "other") == -1);
        check("T03 duplicate with spaces rejected", t.registerUser("  alice  ", "other") == -1);
        check("T04 empty username rejected", t.registerUser("", "pw") == -1);
        check("T05 blank username rejected", t.registerUser("   ", "pw") == -1);
        check("T06 empty password rejected", t.registerUser("bob", "") == -1);
        check("T07 blank password rejected", t.registerUser("bob", "   ") == -1);
        check("T08 second user registered", t.registerUser("bob", "pw123456") == 1);
        check("T09 username is trimmed on register", t.registerUser("  carol  ", "pw123456") == 1);

        check("T10 logged out by default", !isUserLoggedIn());
        check("T11 wrong password rejected", t.login("alice", "wrong") == LOGIN_FAILED);
        check("T12 still logged out after failure", !isUserLoggedIn());
        check("T13 unknown user rejected", t.login("nobody", "pw123456") == LOGIN_FAILED);
        check("T14 empty username rejected", t.login("", "pw123456") == LOGIN_EMPTY);
        check("T15 empty password rejected", t.login("alice", "") == LOGIN_EMPTY);

        check("T16 login success", t.login("alice", "pw123456") == LOGIN_OK);
        check("T17 session username set", getCurrentUsername() == "alice");
        check("T18 isUserLoggedIn true after login", isUserLoggedIn());
        check("T19 member session agrees with global", t.isLoggedIn() && t.getLoggedUser() == "alice");
        check("T20 second login blocked", t.login("bob", "pw123456") == LOGIN_ALREADY);

        t.logout();
        check("T21 logout clears session", !isUserLoggedIn());

        for (int i = 0; i < MAX_LOGIN_FAIL; i++)
        {
            t.login("bob", "bad");
        }
        check("T22 account locked after 5 failures", t.login("bob", "pw123456") == LOGIN_LOCKED);
        check("T23 lock remaining seconds reported", t.getLockRemainSeconds("bob") > 0 &&
              t.getLockRemainSeconds("bob") <= LOCK_MINUTE * 60);
        check("T24 other account not locked", t.getLockRemainSeconds("alice") == 0);
        check("T25 unlocked account still usable", t.login("alice", "pw123456") == LOGIN_OK);

        int postId = -1;
        if (!postMgr.postList.empty())
        {
            postId = postMgr.postList[0].postId;
        }
        else
        {
            postId = postMgr.createPost(1, "unittest3", "unit test post", "unit test body");
        }

        check("T26 favourite added", t.toggleFavourite(postId) == FAVOURITE_ADDED);
        check("T27 favourite listed", t.isMyFavourite(postId));
        check("T28 favourite count one", t.getMyFavouritePostIds().size() == 1);
        check("T29 favourite removed by toggle", t.toggleFavourite(postId) == FAVOURITE_REMOVED);
        check("T30 favourite list empty again", t.getMyFavouritePostIds().empty());
        check("T31 favourite unknown post rejected", t.toggleFavourite(99999) == -1);

        t.logout();
        check("T32 favourite without login rejected", t.toggleFavourite(postId) == -1);
        check("T33 tag without login rejected", t.addTag("cpp") == -1);

        t.login("alice", "pw123456");
        check("T34 add tag", t.addTag("cpp") == 1);
        check("T35 duplicate tag ignored", t.addTag("cpp") == 0);
        check("T36 blank tag rejected", t.addTag("   ") == -1);
        check("T37 tag stored once", t.getMyTags().size() == 1);

        t.printMyProfile();
        t.printMyPosts();
        t.printMyReplies();
        t.printMyFavourites();

        const string good = "_test_member3.txt";
        const string bad = "_test_member3_bad.txt";
        t.saveToFile(good);

        t.logout();
        UserManager u2(postMgr);
        u2.loadFromFile(good);
        check("T38 save/load keeps user", u2.login("alice", "pw123456") == LOGIN_OK);
        check("T39 save/load keeps tag", u2.getMyTags().size() == 1);
        u2.logout();

        ofstream(bad.c_str(), ios::binary) << "2\n5\nab";
        UserManager u3(postMgr);
        u3.loadFromFile(bad);
        check("T40 corrupted file does not crash", !isUserLoggedIn());

        ofstream(bad.c_str(), ios::binary) << "999999999\n";
        UserManager u4(postMgr);
        u4.loadFromFile(bad);
        check("T41 oversized record count rejected", !isUserLoggedIn());

        UserManager u5(postMgr);
        u5.loadFromFile("no_such_member3_file.txt");
        check("T42 missing file starts fresh", u5.registerUser("dave", "pw123456") == 1);

        remove(good.c_str());
        remove(bad.c_str());
        remove((bad + ".bad").c_str());

        captured = quiet.stop();
    }

    check("T43 profile output contains username", captured.find("alice") != string::npos);

    for (size_t i = 0; i < log.size(); i++)
    {
        cout << log[i] << "\n";
    }

    cout << "\n======Unit Test Result (Member3): " << passed
         << " passed, " << failed << " failed ======\n";

    currentLoginUsername = savedLogin;
}
