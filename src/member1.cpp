#include "member1.h"
#include <cstdio>

static const size_t MAX_SAVE_RECORDS = 100000;
static const int DOWNGRADE_NET_THRESHOLD = -3;

PostReplyManager::PostReplyManager()
{
    boardList.push_back(Board{1, "Study", "", 0, true});
    boardList.push_back(Board{2, "Campus Life", "", 0, true});
    boardList.push_back(Board{3, "Sports & Entertainment", "", 0, true});
}

bool PostReplyManager::isBoardExist(int boardId) const
{
    for (auto &b : boardList)
    {
        if (b.boardId == boardId) return true;
    }
    return false;
}

void PostReplyManager::refreshDowngradeAllPosts()
{
    for (size_t i = 0; i < postList.size(); i++)
    {
        updatePostDowngradeStatus(postList[i]);
    }
}

void PostReplyManager::updatePostDowngradeStatus(Post &post)
{
    if (post.status == PostStatus::FLAGGED)
    {
        return;
    }
    if (post.reportCount >= REPORT_THRESHOLD)
    {
        post.status = PostStatus::FLAGGED;
        return;
    }
    // Downgrade is driven by the net vote score (likes - dislikes), not by
    // inactivity. Member2 refreshes post.score before calling this.
    if (post.score <= DOWNGRADE_NET_THRESHOLD)
    {
        post.status = PostStatus::DOWNGRADED;
    }
    else
    {
        post.status = PostStatus::NORMAL;
    }
}

void PostReplyManager::flagPost(Post &post)
{
    post.status = PostStatus::FLAGGED;
}

int PostReplyManager::createPost(int boardId, string authorId, string title, string body)
{
    if (!isBoardExist(boardId))
    {
        cout << "[ERROR] Board ID " << boardId << " does not exist. Post creation rejected.\n";
        return -1;
    }
    if (title.empty() || body.empty())
    {
        cout << "[ERROR] Title and content cannot be empty. Post creation rejected.\n";
        return -1;
    }
    Post p;
    p.postId = nextPostId;
    p.boardId = boardId;
    p.authorId = authorId;
    p.title = title;
    p.body = body;
    p.status = PostStatus::NORMAL;
    p.score = 0;
    p.replyCount = 0;
    p.reportCount = 0;
    p.createdAt = time(nullptr);
    p.lastActivityAt = p.createdAt;
    postList.push_back(p);
    return nextPostId++;
}

int PostReplyManager::createReply(int postId, string authorId, string body)
{
    if (body.empty())
    {
        cout << "[ERROR] Reply content cannot be empty. Reply rejected.\n";
        return -1;
    }

    bool found = false;
    for (auto &p : postList)
    {
        if (p.postId == postId)
        {
            found = true;
            p.lastActivityAt = time(nullptr);
            p.status = PostStatus::NORMAL;
            break;
        }
    }
    if (!found)
    {
        cout << "[ERROR] Post ID " << postId << " does not exist. Reply rejected.\n";
        return -1;
    }

    Reply r;
    r.replyId = nextReplyId;
    r.postId = postId;
    r.authorId = authorId;
    r.body = body;
    r.createdAt = time(nullptr);
    replyList.push_back(r);
    return nextReplyId++;
}

vector<Post> PostReplyManager::getBoardVisiblePosts(int boardId)
{
    refreshDowngradeAllPosts();
    vector<Post> res;
    for (auto &p : postList)
    {
        if (p.boardId == boardId && p.status != PostStatus::DOWNGRADED)
        {
            res.push_back(p);
        }
    }
    return res;
}

Post* PostReplyManager::getPostById(int postId)
{
    refreshDowngradeAllPosts();
    for (auto &p : postList)
    {
        if (p.postId == postId)
        {
            return &p;
        }
    }
    return nullptr;
}

vector<Reply> PostReplyManager::getRepliesOfPost(int postId)
{
    vector<Reply> res;
    for (auto &r : replyList)
    {
        if (r.postId == postId)
        {
            res.push_back(r);
        }
    }
    return res;
}

void PostReplyManager::printBoards()
{
    cout << "\n=====Board List=====\n";
    for (auto &b : boardList)
    {
        cout << b.boardId << ". " << b.boardName << endl;
    }
}

void PostReplyManager::printBoardPosts(int boardId)
{
    auto posts = getBoardVisiblePosts(boardId);
    cout << "\n---Board Post List (Downgraded Posts Filtered)---\n";
    if (posts.empty())
    {
        cout << "No visible posts\n";
        return;
    }
    for (auto &p : posts)
    {
        cout << "postId:" << p.postId << "|Title:" << p.title
             << "|Status:" << (p.status == PostStatus::DOWNGRADED ? "DOWNGRADED" : (p.status == PostStatus::FLAGGED ? "FLAGGED" : "NORMAL")) << endl;
    }
}

void PostReplyManager::printPostDetail(int postId)
{
    Post* p = getPostById(postId);
    if (p == nullptr)
    {
        cout << "Post does not exist\n";
        return;
    }
    cout << "\n========Post Detail postId:" << p->postId << "========\n";
    cout << "Title: " << p->title << endl;
    cout << "Content: " << p->body << endl;
    cout << "Downgraded: " << (p->status == PostStatus::DOWNGRADED ? "YES" : "NO") << endl;
    cout << "---Reply List---\n";
    auto rep = getRepliesOfPost(postId);
    for (auto &r : rep)
    {
        cout << ">>Reply:" << r.body << endl;
    }
}

void PostReplyManager::writeStr(ofstream &fout, const string &s)
{
    fout << s.size() << "\n" << s << "\n";
}

string PostReplyManager::readStr(ifstream &fin)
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

void PostReplyManager::saveToFile(const string &filename)
{
    ofstream fout(filename);
    if (!fout)
    {
        cout << "[WARN] Cannot open file to save: " << filename << "\n";
        return;
    }
    fout << boardList.size() << "\n";
    for (auto &b : boardList)
    {
        fout << b.boardId << "\n";
        writeStr(fout, b.boardName);
        writeStr(fout, b.description);
        fout << b.postCount << "\n";
        fout << (b.visibility ? 1 : 0) << "\n";
    }
    fout << postList.size() << "\n";
    for (auto &p : postList)
    {
        fout << p.postId << "\n" << p.boardId << "\n";
        writeStr(fout, p.authorId);
        fout << static_cast<int>(p.status) << "\n"
             << p.score << "\n"
             << p.replyCount << "\n"
             << p.reportCount << "\n"
             << (long long)p.createdAt << "\n"
             << (long long)p.lastActivityAt << "\n";
        writeStr(fout, p.title);
        writeStr(fout, p.body);
    }
    fout << replyList.size() << "\n";
    for (auto &r : replyList)
    {
        fout << r.replyId << "\n" << r.postId << "\n";
        writeStr(fout, r.authorId);
        fout << (long long)r.createdAt << "\n";
        writeStr(fout, r.body);
    }
    fout << nextPostId << "\n" << nextReplyId << "\n";
    fout.close();
    cout << "[INFO] Data saved to " << filename << "\n";
}

void PostReplyManager::loadFromFile(const string &filename)
{
    ifstream fin(filename, ios::binary);
    if (!fin)
    {
        cout << "[INFO] No save file found, starting fresh.\n";
        return;
    }

    vector<Board> newBoards;
    vector<Post> newPosts;
    vector<Reply> newReplies;
    int newNextPostId = 1;
    int newNextReplyId = 1;
    bool ok = true;

    size_t boardCount = 0;
    if (!(fin >> boardCount) || boardCount > MAX_SAVE_RECORDS)
    {
        ok = false;
    }
    fin.ignore(10000, '\n');

    for (size_t i = 0; ok && i < boardCount; i++)
    {
        Board b;
        b.boardId = 0;
        b.postCount = 0;
        b.visibility = true;
        int visible = 0;
        if (!(fin >> b.boardId))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        b.boardName = readStr(fin);
        b.description = readStr(fin);
        if (b.boardName.empty() || !(fin >> b.postCount) || !(fin >> visible))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        b.visibility = (visible == 1);
        newBoards.push_back(b);
    }

    size_t postCount = 0;
    if (ok && !(fin >> postCount))
    {
        ok = false;
    }
    if (ok && postCount > MAX_SAVE_RECORDS)
    {
        ok = false;
    }
    fin.ignore(10000, '\n');

    for (size_t i = 0; ok && i < postCount; i++)
    {
        Post p;
        p.postId = 0;
        p.boardId = 0;
        p.status = PostStatus::NORMAL;
        p.score = 0;
        p.replyCount = 0;
        p.reportCount = 0;
        p.createdAt = 0;
        p.lastActivityAt = 0;
        int status = 0;
        long long createdAt = 0;
        long long lastActivityAt = 0;

        if (!(fin >> p.postId) || !(fin >> p.boardId))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        p.authorId = readStr(fin);
        if (!(fin >> status) || !(fin >> p.score) || !(fin >> p.replyCount) ||
            !(fin >> p.reportCount) || !(fin >> createdAt) || !(fin >> lastActivityAt))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        if (p.authorId.empty() || status < 0 || status > 2)
        {
            ok = false;
            break;
        }
        p.status = static_cast<PostStatus>(status);
        p.createdAt = (time_t)createdAt;
        p.lastActivityAt = (time_t)lastActivityAt;
        p.title = readStr(fin);
        p.body = readStr(fin);
        if (p.title.empty())
        {
            ok = false;
            break;
        }
        newPosts.push_back(p);
    }

    size_t replyCount = 0;
    if (ok && !(fin >> replyCount))
    {
        ok = false;
    }
    if (ok && replyCount > MAX_SAVE_RECORDS)
    {
        ok = false;
    }
    fin.ignore(10000, '\n');

    for (size_t i = 0; ok && i < replyCount; i++)
    {
        Reply r;
        r.replyId = 0;
        r.postId = 0;
        r.createdAt = 0;
        long long createdAt = 0;

        if (!(fin >> r.replyId) || !(fin >> r.postId))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        r.authorId = readStr(fin);
        if (!(fin >> createdAt))
        {
            ok = false;
            break;
        }
        fin.ignore(10000, '\n');
        r.createdAt = (time_t)createdAt;
        r.body = readStr(fin);
        if (r.authorId.empty() || r.body.empty())
        {
            ok = false;
            break;
        }
        newReplies.push_back(r);
    }

    if (ok && !(fin >> newNextPostId))
    {
        ok = false;
    }
    if (ok && !(fin >> newNextReplyId))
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

    for (size_t i = 0; i < newPosts.size(); i++)
    {
        if (newPosts[i].postId >= newNextPostId)
        {
            newNextPostId = newPosts[i].postId + 1;
        }
    }
    for (size_t i = 0; i < newReplies.size(); i++)
    {
        if (newReplies[i].replyId >= newNextReplyId)
        {
            newNextReplyId = newReplies[i].replyId + 1;
        }
    }
    if (newNextPostId <= 0)
    {
        newNextPostId = 1;
    }
    if (newNextReplyId <= 0)
    {
        newNextReplyId = 1;
    }

    boardList = newBoards;
    postList = newPosts;
    replyList = newReplies;
    nextPostId = newNextPostId;
    nextReplyId = newNextReplyId;

    cout << "[INFO] Data loaded from " << filename
         << " (boards: " << boardList.size()
         << ", posts: " << postList.size()
         << ", replies: " << replyList.size() << ")\n";
}

void PostReplyManager::runUnitTest()
{
    cout << "\n======[Unit Test Start] Member1 Module ======\n";
    int passed = 0, failed = 0;

    int pid = createPost(2, "1001", "Test Post", "Wait for auto downgrade");
    if (pid > 0) { cout << "[PASS] T1 create post in valid board\n"; passed++; }
    else { cout << "[FAIL] T1 create post in valid board\n"; failed++; }

    int bad = createPost(999, "1001", "x", "y");
    if (bad == -1) { cout << "[PASS] T2 invalid board ID rejected\n"; passed++; }
    else { cout << "[FAIL] T2 invalid board ID rejected\n"; failed++; }

    int badRep = createReply(99999, "1001", "hello");
    if (badRep == -1) { cout << "[PASS] T3 reply to non-existent post rejected\n"; passed++; }
    else { cout << "[FAIL] T3 reply to non-existent post rejected\n"; failed++; }

    refreshDowngradeAllPosts();
    Post* p = getPostById(pid);
    if (p && p->status != PostStatus::DOWNGRADED) { cout << "[PASS] T4 new post not downgraded initially\n"; passed++; }
    else { cout << "[FAIL] T4 new post not downgraded initially\n"; failed++; }

    cout << "Waiting " << (DOWNGRADE_THRESHOLD + 1) << " seconds to verify auto-downgrade...\n";
    time_t waitStart = time(nullptr);
    while (time(nullptr) - waitStart <= DOWNGRADE_THRESHOLD) { }
    refreshDowngradeAllPosts();
    p = getPostById(pid);
    if (p && p->status == PostStatus::DOWNGRADED) { cout << "[PASS] T5 post auto-downgraded after threshold\n"; passed++; }
    else { cout << "[FAIL] T5 post auto-downgraded after threshold\n"; failed++; }

    int rid = createReply(pid, "1001", "new reply restores post");
    p = getPostById(pid);
    if (rid > 0 && p && p->status != PostStatus::DOWNGRADED) { cout << "[PASS] T6 reply restores post from downgrade\n"; passed++; }
    else { cout << "[FAIL] T6 reply restores post from downgrade\n"; failed++; }

    cout << "\n======Unit Test Result: " << passed << " passed, " << failed << " failed ======\n";
}
