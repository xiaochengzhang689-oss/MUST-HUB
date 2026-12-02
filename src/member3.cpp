#include "member3.h"

string currentLoginUsername = "";

void UserManager::writeStr(ofstream &fout, const string &s)
{
    fout << s.size() << "\n" << s << "\n";
}

string UserManager::readStr(ifstream &fin)
{
    size_t len;
    fin >> len;
    fin.ignore();
    string s(len, '\0');
    fin.read(&s[0], (streamsize)len);
    fin.ignore();
    return s;
}

UserManager::UserManager(PostReplyManager& mgr) : postMgr(mgr), nextFavouriteId(1)
{
}

int UserManager::registerUser(string username, string password)
{
    if (username.empty() || password.empty())
    {
        cout << "[ERROR] Username and password cannot be empty.\n";
        return -1;
    }

    for (size_t i = 0; i < userList.size(); i++)
    {
        if (userList[i].username == username)
        {
            cout << "[ERROR] Username already exists.\n";
            return -1;
        }
    }

    User u;
    u.username = username;
    u.password = password;
    u.createdAt = time(nullptr);
    userList.push_back(u);
    return 1;
}

int UserManager::login(string username, string password)
{
    for (size_t i = 0; i < userList.size(); i++)
    {
        if (userList[i].username == username && userList[i].password == password)
        {
            currentLoginUsername = userList[i].username;
            return 1;
        }
    }
    cout << "[ERROR] Invalid username or password.\n";
    return -1;
}

void UserManager::logout()
{
    currentLoginUsername = "";
}

int UserManager::toggleFavourite(int postId)
{
    if (currentLoginUsername.empty())
    {
        cout << "[ERROR] Please login first.\n";
        return -1;
    }

    Post* targetPost = postMgr.getPostById(postId);
    if (targetPost == nullptr)
    {
        cout << "[ERROR] Post not found.\n";
        return -1;
    }

    for (size_t i = 0; i < favouriteList.size(); i++)
    {
        if (favouriteList[i].userId == currentLoginUsername && favouriteList[i].postId == postId)
        {
            favouriteList.erase(favouriteList.begin() + i);
            return 1;
        }
    }

    Favourite f;
    f.favouriteId = nextFavouriteId;
    f.postId = postId;
    f.userId = currentLoginUsername;
    f.savedAt = time(nullptr);
    favouriteList.push_back(f);
    nextFavouriteId++;
    return 1;
}

vector<Post> UserManager::getMyPosts()
{
    vector<Post> res;
    if (currentLoginUsername.empty())
        return res;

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
    if (currentLoginUsername.empty())
        return res;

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
    if (currentLoginUsername.empty())
        return res;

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
    auto posts = getMyPosts();
    cout << "\n--- My Posts ---\n";
    if (posts.empty())
    {
        cout << "No visible posts\n";
        return;
    }
    for (auto& p : posts)
    {
        cout << "postId:" << p.postId << "|Title:" << p.title << endl;
    }
}

void UserManager::printMyReplies()
{
    auto replies = getMyReplies();
    cout << "\n--- My Replies ---\n";
    if (replies.empty())
    {
        cout << "No replies found\n";
        return;
    }
    for (auto& r : replies)
    {
        cout << "replyId:" << r.replyId << "|postId:" << r.postId << "|Content:" << r.body << endl;
    }
}

void UserManager::printMyFavourites()
{
    auto ids = getMyFavouritePostIds();
    cout << "\n--- My Favourites ---\n";
    if (ids.empty())
    {
        cout << "No favourites found\n";
        return;
    }
    for (int pid : ids)
    {
        Post* p = postMgr.getPostById(pid);
        if (p != nullptr)
        {
            cout << "postId:" << p->postId << "|Title:" << p->title << endl;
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
    for (auto& u : userList)
    {
        writeStr(fout, u.username);
        writeStr(fout, u.password);
        fout << (long long)u.createdAt << "\n";
        fout << u.tags.size() << "\n";
        for (auto& t : u.tags)
        {
            writeStr(fout, t);
        }
    }

    fout << favouriteList.size() << "\n";
    for (auto& f : favouriteList)
    {
        fout << f.favouriteId << "\n";
        writeStr(fout, f.userId);
        fout << f.postId << "\n";
        fout << (long long)f.savedAt << "\n";
    }

    fout << nextFavouriteId << "\n";

    fout.close();
    cout << "[INFO] Data saved to " << filename << "\n";
}

void UserManager::loadFromFile(const string &filename)
{
    ifstream fin(filename);
    if (!fin)
    {
        cout << "[INFO] No save file found, starting fresh.\n";
        return;
    }

    userList.clear();
    favouriteList.clear();

    size_t userCount;
    fin >> userCount;
    fin.ignore();
    for (size_t i = 0; i < userCount; i++)
    {
        User u;
        u.username = readStr(fin);
        u.password = readStr(fin);
        long long ct;
        fin >> ct;
        fin.ignore();
        u.createdAt = (time_t)ct;
        size_t tagCount;
        fin >> tagCount;
        fin.ignore();
        for (size_t j = 0; j < tagCount; j++)
        {
            u.tags.push_back(readStr(fin));
        }
        userList.push_back(u);
    }

    size_t favCount;
    fin >> favCount;
    fin.ignore();
    for (size_t i = 0; i < favCount; i++)
    {
        Favourite f;
        fin >> f.favouriteId;
        fin.ignore();
        f.userId = readStr(fin);
        fin >> f.postId;
        fin.ignore();
        long long st;
        fin >> st;
        fin.ignore();
        f.savedAt = (time_t)st;
        favouriteList.push_back(f);
    }

    fin >> nextFavouriteId;
    fin.ignore();

    fin.close();
    cout << "[INFO] Data loaded from " << filename << "\n";
}

void UserManager::runUnitTest()
{
    cout << "\n======[Unit Test Start] Member3 Module ======\n";

    int r1 = registerUser("testuser1", "123456");
    if (r1 > 0) cout << "[PASS] Register normal user success\n";
    else cout << "[FAIL] Register normal user failed\n";

    int r2 = registerUser("testuser1", "123456");
    if (r2 == -1) cout << "[PASS] Duplicate username rejected\n";
    else cout << "[FAIL] Duplicate username not rejected\n";

    int loginRes = login("testuser1", "123456");
    if (loginRes > 0 && currentLoginUsername == "testuser1")
        cout << "[PASS] Login success, current user set correctly\n";
    else
        cout << "[FAIL] Login failed\n";

    logout();
    int badLogin = login("testuser1", "wrongpass");
    if (badLogin == -1 && currentLoginUsername.empty())
        cout << "[PASS] Wrong password login rejected\n";
    else
        cout << "[FAIL] Wrong password login not rejected\n";

    login("testuser1", "123456");
    cout << "\n====== Unit Test Finished ======\n";
}
