#include <iostream>
#include <string>
#include <sstream>
#include "member1.h"
#include "member2.h"
#include "member3.h"
#include "member4.h"
using namespace std;

int readInt(const string& prompt)
{
    cout << prompt;
    int v;
    while(!(cin >> v))
    {
        if(cin.eof())
        {
            cin.clear();
            return -1;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid number, please re-enter: ";
    }
    cin.ignore(10000, '\n');
    return v;
}

int main()
{
    system("chcp 65001 > nul");

    PostReplyManager mgr;
    mgr.loadFromFile("member1_data.txt");
    PopularityModule popularity(mgr);
    UserManager um(mgr);
    um.loadFromFile("member3_data.txt");

    SensitiveWordFilter filter;
    filter.addWord("idiot");
    filter.addWord("badschool");
    filter.addWord("cheat");
    filter.addWord("ghostwrite");
    filter.addWord("gambling");
    filter.addWord("cheathack");
    filter.addWord("fuck");
    filter.addWord("shit");
    filter.addWord("wechattransfer");
    filter.loadFromFile("sensitive_words.txt");

    ReportManager reportMgr(3);
    reportMgr.loadFromFile("reports.csv");

    ContentSecurity security(filter, reportMgr, &mgr);

    int opt;
    while(true)
    {
        cout << "\n=====[Main Menu | Integrated System]=====\n";
        if(isUserLoggedIn())
            cout << "Login status: " << getCurrentUsername() << "\n";
        else
            cout << "Login status: not logged in\n";
        cout << "----------------------------------------\n";
        cout << "1. View Board List\n";
        cout << "2. Create Post\n";
        cout << "3. View Visible Posts In Board\n";
        cout << "4. Open Post Detail (Include Downgraded)\n";
        cout << "5. Add Reply\n";
        cout << "6. Run Module1 Unit Test\n";
        cout << "7. Save Post Data To File\n";
        cout << "8. Load Post Data From File\n";
        cout << "9. Like or Dislike Post\n";
        cout << "10. Like or Dislike Reply\n";
        cout << "11. View Hot Post Ranking\n";
        cout << "12. View Latest Posts\n";
        cout << "13. View Post Popularity\n";
        cout << "14. Register User\n";
        cout << "15. Login\n";
        cout << "16. Logout\n";
        cout << "17. Favourite / Unfavourite a Post\n";
        cout << "18. View My Posts\n";
        cout << "19. View My Replies\n";
        cout << "20. View My Favourites\n";
        cout << "21. Save User Data To File\n";
        cout << "22. Load User Data From File\n";
        cout << "23. Run Member3 Unit Test\n";
        cout << "24. Check Sensitive Words (Post)\n";
        cout << "25. Check Sensitive Words (Reply)\n";
        cout << "26. Report a Post\n";
        cout << "27. View Marked Posts\n";
        cout << "28. Save Report Data To File\n";
        cout << "29. Load Report Data From File\n";
        cout << "30. Run Member4 Unit Test\n";
        cout << "31. My Profile\n";
        cout << "32. Add My Tag\n";
        cout << "0. Exit\n";
        cout << "Please input option: ";

        string optionLine;
        if(!getline(cin, optionLine))
        {
            cout << "\nInput closed, exiting.\n";
            break;
        }
        stringstream optionStream(optionLine);
        char extra;
        if(!(optionStream >> opt) ||
            (optionStream >> extra))
        {
            cout << "Invalid input. Please enter only a number.\n";
            continue;
        }
        if(opt == 0) break;
        else if(opt ==1)
        {
            mgr.printBoards();
        }
        else if(opt ==2)
        {
            int bid;
            string uid, title, content;
            if(!isUserLoggedIn())
            {
                cout << "Please login first.\n";
                continue;
            }
            uid = getCurrentUsername();
            bid = readInt("Input Board ID: ");
            cout << "Post Title: ";
            getline(cin, title);
            cout << "Post Content: ";
            getline(cin, content);

            CheckResult cr = security.checkPost(title, content);
            if(!cr.allowed) {
                cout << "[BLOCKED] " << cr.message << "\n";
                if(!cr.matchedWords.empty()) {
                    cout << "Matched words: ";
                    for(auto& w : cr.matchedWords) cout << w << " ";
                    cout << "\n";
                }
                continue;
            }

            int newPid = mgr.createPost(bid, uid, title, content);
            if(newPid > 0)
                cout<<"Post created successfully, postId="<<newPid<<endl;
        }
        else if(opt ==3)
        {
            int bid;
            bid = readInt("Input Board ID: ");
            mgr.printBoardPosts(bid);
        }
        else if(opt ==4)
        {
            int pid;
            pid = readInt("Input Post ID: ");
            mgr.printPostDetail(pid);
            if(reportMgr.isMarked(pid)) {
                cout << "[WARNING] This post has been marked by reports.\n";
            }
        }
        else if(opt ==5)
        {
            int pid;
            string ruid, c;
            if(!isUserLoggedIn())
            {
                cout << "Please login first.\n";
                continue;
            }
            ruid = getCurrentUsername();
            pid = readInt("Reply to Post ID: ");
            cout << "Reply Content: ";
            getline(cin, c);

            CheckResult cr = security.checkReply(c);
            if(!cr.allowed) {
                cout << "[BLOCKED] " << cr.message << "\n";
                if(!cr.matchedWords.empty()) {
                    cout << "Matched words: ";
                    for(auto& w : cr.matchedWords) cout << w << " ";
                    cout << "\n";
                }
                continue;
            }

            int rid = mgr.createReply(pid, ruid, c);
            if(rid > 0)
                cout<<"Reply created successfully replyId="<<rid<<endl;
        }
        else if(opt ==6)
        {
            mgr.runUnitTest();
        }
        else if(opt ==7)
        {
            mgr.saveToFile("member1_data.txt");
        }
        else if(opt ==8)
        {
            mgr.loadFromFile("member1_data.txt");
        }
        else if(opt == 9)
        {
            int postId;
            int voteOption;

            if(!isUserLoggedIn())
            {
                cout << "Please login first.\n";
                continue;
            }
            string userId = getCurrentUsername();
            postId = readInt("Input Post ID: ");
            cout << "1. Like\n";
            cout << "2. Dislike\n";
            voteOption = readInt("Input vote option: ");
            VoteType voteType;
            if(voteOption == 1)
            {
                voteType = UP_VOTE;
            }
            else if(voteOption == 2)
            {
                voteType = DOWN_VOTE;
            }
            else
            {
                cout << "Invalid vote option.\n";
                continue;
            }
            popularity.votePost(
                postId,
                userId,
                voteType
            );
        }
        else if(opt == 10)
        {
            int postId;
            int replyId;
            int voteOption;
            if(!isUserLoggedIn())
            {
                cout << "Please login first.\n";
                continue;
            }
            string userId = getCurrentUsername();
            postId = readInt("Input Post ID: ");
            replyId = readInt("Input Reply ID: ");
            cout << "1. Like\n";
            cout << "2. Dislike\n";
            voteOption = readInt("Input vote option: ");
            VoteType voteType;
            if(voteOption == 1)
            {
                voteType = UP_VOTE;
            }
            else if(voteOption == 2)
            {
                voteType = DOWN_VOTE;
            }
            else
            {
                cout << "Invalid vote option.\n";
                continue;
            }
            popularity.voteReply(
                postId,
                replyId,
                userId,
                voteType
            );
        }
        else if(opt == 11)
        {
            int limit;
            int boardId;
            limit = readInt("Input ranking limit: ");
            boardId = readInt("Input Board ID (-1 for all boards): ");
            popularity.printHotPosts(
                limit,
                boardId
            );
        }
        else if(opt == 12)
        {
            int limit;
            int boardId;
            limit = readInt("Input post limit: ");
            boardId = readInt("Input Board ID (-1 for all boards): ");
            popularity.printLatestPosts(
                limit,
                boardId
            );
        }
        else if(opt == 13)
        {
            int postId;
            postId = readInt("Input Post ID: ");
            popularity.printPostPopularity(postId);
        }
        else if(opt == 14)
        {
            string uname, pwd;
            cout << "Input Username: "; cin >> uname;
            cout << "Input Password: "; cin >> pwd;
            cin.ignore(10000, '\n');
            int r = um.registerUser(uname, pwd);
            if(r > 0) cout << "Register success.\n";
        }
        else if(opt == 15)
        {
            string uname, pwd;
            cout << "Input Username: "; cin >> uname;
            cout << "Input Password: "; cin >> pwd;
            cin.ignore(10000, '\n');
            int r = um.login(uname, pwd);
            if(r == LOGIN_OK) cout << "Login success.\n";
        }
        else if(opt == 16)
        {
            um.logout();
        }
        else if(opt == 17)
        {
            int postId;
            postId = readInt("Input Post ID: ");
            um.toggleFavourite(postId);
        }
        else if(opt == 18)
        {
            um.printMyPosts();
        }
        else if(opt == 19)
        {
            um.printMyReplies();
        }
        else if(opt == 20)
        {
            um.printMyFavourites();
        }
        else if(opt == 21)
        {
            um.saveToFile("member3_data.txt");
        }
        else if(opt == 22)
        {
            um.loadFromFile("member3_data.txt");
        }
        else if(opt == 23)
        {
            um.runUnitTest();
        }
        else if(opt == 24)
        {
            string title, content;
            cout << "Post Title: ";
            getline(cin, title);
            cout << "Post Content: ";
            getline(cin, content);
            CheckResult cr = security.checkPost(title, content);
            cout << (cr.allowed ? "PASS" : "BLOCKED") << ": " << cr.message << "\n";
            if(!cr.matchedWords.empty()) {
                cout << "Matched words: ";
                for(auto& w : cr.matchedWords) cout << w << " ";
                cout << "\n";
            }
        }
        else if(opt == 25)
        {
            string content;
            cout << "Reply Content: ";
            getline(cin, content);
            CheckResult cr = security.checkReply(content);
            cout << (cr.allowed ? "PASS" : "BLOCKED") << ": " << cr.message << "\n";
            if(!cr.matchedWords.empty()) {
                cout << "Matched words: ";
                for(auto& w : cr.matchedWords) cout << w << " ";
                cout << "\n";
            }
        }
        else if(opt == 26)
        {
            int pid;
            if(!isUserLoggedIn())
            {
                cout << "Please login first.\n";
                continue;
            }
            pid = readInt("Input Post ID: ");
            ReportStatus s = security.reportPostAsCurrentUser(pid);
            if(s == ReportStatus::SUCCESS) {
                cout << "Report submitted successfully.\n";
                cout << "Reports on this post: " << reportMgr.getReportCount(pid) << "\n";
                if(security.isPostMarked(pid)) {
                    cout << "This post is now flagged (threshold reached).\n";
                }
            } else if(s == ReportStatus::DUPLICATE) {
                cout << "You have already reported this post.\n";
            } else {
                cout << "Invalid input.\n";
            }
        }
        else if(opt == 27)
        {
            vector<int> marked = reportMgr.getMarkedPosts();
            cout << "\n--- Marked Posts ---\n";
            if(marked.empty()) {
                cout << "No marked posts.\n";
            } else {
                for(int id : marked) {
                    cout << "Post ID: " << id
                         << " (Reports: " << reportMgr.getReportCount(id) << ")\n";
                }
            }
        }
        else if(opt == 28)
        {
            if(reportMgr.saveToFile("reports.csv")) {
                cout << "Report data saved to reports.csv\n";
            } else {
                cout << "Failed to save report data.\n";
            }
        }
        else if(opt == 29)
        {
            reportMgr.loadFromFile("reports.csv");
            cout << "Report data loaded from reports.csv\n";
        }
        else if(opt == 30)
        {
            runMember4UnitTest();
        }
        else if(opt == 31)
        {
            um.printMyProfile();
        }
        else if(opt == 32)
        {
            string tag;
            cout << "Input Tag: ";
            getline(cin, tag);
            um.addTag(tag);
        }
        else
        {
            cout << "Invalid option.\n";
        }
    }

    mgr.saveToFile("member1_data.txt");
    um.saveToFile("member3_data.txt");
    reportMgr.saveToFile("reports.csv");

    cout << "Program Terminated\n";
    return 0;
}
