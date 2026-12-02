#include "member1.h"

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
    time_t now = time(nullptr);
    for (auto &p : postList)
    {
        time_t delta = now - p.lastActivityAt;
        if (delta > DOWNGRADE_THRESHOLD)
        {
            p.status = PostStatus::DOWNGRADED;
        }
    }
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
             << "|Downgraded:" << (p.status == PostStatus::DOWNGRADED ? "Yes" : "No") << endl;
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
    size_t len;
    fin >> len;
    fin.ignore();
    string s(len, '\0');
    fin.read(&s[0], (streamsize)len);
    fin.ignore();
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
    ifstream fin(filename);
    if (!fin)
    {
        cout << "[INFO] No save file found, starting fresh.\n";
        return;
    }
    boardList.clear();
    postList.clear();
    replyList.clear();
    size_t nb;
    fin >> nb;
    fin.ignore();
    for (size_t i = 0; i < nb; i++)
    {
        int id;
        fin >> id;
        fin.ignore();
        Board b;
        b.boardId = id;
        b.boardName = readStr(fin);
        b.description = readStr(fin);
        fin >> b.postCount;
        int vis;
        fin >> vis;
        b.visibility = (vis == 1);
        fin.ignore();
        boardList.push_back(b);
    }
    size_t np;
    fin >> np;
    fin.ignore();
    for (size_t i = 0; i < np; i++)
    {
        int pid, bid;
        fin >> pid >> bid;
        fin.ignore();
        Post p;
        p.postId = pid;
        p.boardId = bid;
        p.authorId = readStr(fin);
        int st, score, replyCount, reportCount;
        long long ct, lat;
        fin >> st >> score >> replyCount >> reportCount >> ct >> lat;
        fin.ignore();
        p.status = static_cast<PostStatus>(st);
        p.score = score;
        p.replyCount = replyCount;
        p.reportCount = reportCount;
        p.createdAt = (time_t)ct;
        p.lastActivityAt = (time_t)lat;
        p.title = readStr(fin);
        p.body = readStr(fin);
        postList.push_back(p);
    }
    size_t nr;
    fin >> nr;
    fin.ignore();
    for (size_t i = 0; i < nr; i++)
    {
        int rid, pid;
        fin >> rid >> pid;
        fin.ignore();
        Reply r;
        r.replyId = rid;
        r.postId = pid;
        r.authorId = readStr(fin);
        long long ct;
        fin >> ct;
        fin.ignore();
        r.createdAt = (time_t)ct;
        r.body = readStr(fin);
        replyList.push_back(r);
    }
    fin >> nextPostId >> nextReplyId;
    fin.ignore();
    fin.close();
    cout << "[INFO] Data loaded from " << filename << "\n";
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
