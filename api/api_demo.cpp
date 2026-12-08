#include "musthub_api.h"

#include <iostream>

using namespace std;
using namespace musthub;

static void showResult(const string &title, const ApiResult &r)
{
    cout << title << " -> code=" << r.code
         << " id=" << r.id
         << " state=" << (r.state ? "true" : "false")
         << " message=" << r.message << "\n";
}

int main()
{
    MustHubApi api;
    api.loadAll();

    SessionInfo session = api.session();
    cout << "session = " << (session.loggedIn ? session.username : "guest") << "\n";

    showResult("registerUser", api.registerUser("gui_demo", "pw123456"));
    showResult("login", api.login("gui_demo", "pw123456"));
    showResult("addTag", api.addTag("gui"));

    vector<BoardInfo> boards = api.boards();
    for (size_t i = 0; i < boards.size(); i++)
    {
        cout << "board " << boards[i].boardId << " = " << boards[i].boardName << "\n";
    }

    ApiResult created = api.createPost(1, "GUI demo post", "created through the api");
    showResult("createPost", created);

    ApiResult blocked = api.createPost(1, "bad title", "this contains cheat");
    showResult("createPost blocked", blocked);

    int postId = created.id;
    showResult("createReply", api.createReply(postId, "reply through the api"));
    showResult("votePost", api.votePost(postId, 1));
    showResult("votePost again", api.votePost(postId, 1));
    showResult("toggleFavourite", api.toggleFavourite(postId));
    showResult("reportPost", api.reportPost(postId));

    PostInfo post;
    vector<ReplyInfo> replies;
    if (api.postDetail(postId, post, replies))
    {
        cout << "detail = " << post.title
             << " status=" << post.status
             << " likes=" << post.likes
             << " dislikes=" << post.dislikes
             << " replies=" << replies.size()
             << " favourited=" << (post.favourited ? "true" : "false") << "\n";
    }

    vector<PostInfo> hot = api.hotPosts(5, -1);
    cout << "hot posts = " << hot.size() << "\n";
    for (size_t i = 0; i < hot.size(); i++)
    {
        cout << "  " << hot[i].postId << " " << hot[i].title
             << " likes=" << hot[i].likes << " replies=" << hot[i].replyCount << "\n";
    }

    vector<PostInfo> mine = api.myPosts();
    cout << "my posts = " << mine.size() << "\n";

    showResult("logout", api.logout());
    showResult("vote after logout", api.votePost(postId, 1));
    showResult("login wrong password", api.login("gui_demo", "wrong"));

    api.saveAll();
    return 0;
}
