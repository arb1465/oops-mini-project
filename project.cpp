#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <iomanip>

using namespace std;
class User;

class SocialMedia {
private:
    vector<User> users;
    User* currentUser = nullptr;
    User* searcheduser = nullptr;

public:
    void registerUser();
    bool login();
    bool loginVerify();
    bool searchUser();
    void post();
    void friendRequest();
    void displayPosts();
    void sendFriendRequest(User& sender, User& receiver);
    void displayFriends();
    void displayFriendRequests();
    void acceptFriendRequest(User& requester);
    void rejectFriendRequest(User& requester);
    void displayProfile();
    void logout(); 

    User* getCurrentUser();
    User* getsearcheduser();
};

class User {
protected:
    string username;
    string password;
    vector<string> posts;
    vector<User*> friends;
    vector<User*> friendRequests;
public:
    User(string uname, string pwd) : username(uname), password(pwd) {}

    virtual void displayProfile() {
        ofstream profiledata;
        profiledata.open("ProfileData", ios :: app);
        cout << "Username: " << username << endl;
        profiledata << username << "\n";
        cout << "Posts:\n";
        for (const string& post : posts) {
            cout << "--> " << post << endl;
            profiledata << post << "\n";
        }
        profiledata << "\n";
        profiledata.close();
        displayFriends();
    }

    void addPost(string post) {
        posts.push_back(post);
    }

    void displayFriends() {
        cout << "Friends: \n";
        if (friends.empty()) {
            cout << "No Friends found\n";
            return;
        }
        for (const User* friendUser : friends) {
            cout << "--> " << friendUser->username << endl;
        }
    }

    void displayFriendRequests() {
        cout << "\nFriend Requests:\n";
        if (friendRequests.empty()) {
            cout << "No Friend Requests found\n";
            return;
        }
        for (const User* requester : friendRequests) {
            cout << "--> " << requester->username << endl;
        }
    }

    void acceptFriendRequest(User& requester) {
        friends.push_back(&requester);
        requester.friends.push_back(this);

        auto it = find(friendRequests.begin(), friendRequests.end(), &requester);
        if (it != friendRequests.end()) {
            friendRequests.erase(it);
        }

        cout << "Friend request from " << requester.username << " accepted!\n";
    }

    void rejectFriendRequest(User& requester) {
        auto it = find(friendRequests.begin(), friendRequests.end(), &requester);
        if (it != friendRequests.end()) {
            friendRequests.erase(it);
        }

        cout << "Friend request from " << requester.username << " rejected.\n";
    }

    friend void sendFriendRequest(User& sender, User& receiver);
    friend class SocialMedia;
};

void SocialMedia::registerUser() {
    string username, password;
    cout << "Enter a username: ";
    cin >> username;
    cout << "Enter a password: ";
    cin >> password;

    ofstream outdata;
    outdata.open("Registraion", ios :: app);
    outdata << username << "\t";
    outdata << password << "\n\n";
    outdata.close();

    users.push_back(User(username, password));
    cout << "Registration successful!\n\n";
}

bool SocialMedia::login() {
    string username, password;
    cout << "Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;

    for (User& user : users) {
        if (user.username == username && user.password == password) {
            currentUser = &user;
            cout << "Login successful!\n";
            return true;
        }
    }

    cout << "Invalid username or password. Login failed.\n";
    return false;
}

bool SocialMedia::loginVerify() {
    if (currentUser == nullptr) {
        cout << "Please log in first.\n";
        return false;
    } 
    else {
        return true;
    }
}

bool SocialMedia::searchUser() {
    string username;
    cout << "Enter the username to search: ";
    cin >> username;

    for (User& user : users) {
        if (user.username == username) {
            searcheduser = &user;
            return true;
        }
    }

    cout << "User not found.\n";
    return false;
}

void SocialMedia::post() {
    if (!loginVerify()) {
        return;
    }

    string post;
    cout << "Enter your post: ";
    cin.ignore();
    getline(cin, post);

    ofstream postdata;
    postdata.open("Post", ios :: app);
    postdata << post << "\n\n";
    postdata.close();

    currentUser->addPost(post);
    cout << "Post added successfully!\n";
}

void SocialMedia::friendRequest() {
    if (!loginVerify()) {
        return;
    }

    string username;
    cout << "Enter the username to send a friend request: ";
    cin >> username;

    User* receiver = nullptr;

    for (User& user : users) {
        if (user.username == username) {
            receiver = &user;
            break;
        }
    }

    if (receiver) {
        sendFriendRequest(*getCurrentUser(), *receiver);
    } 
    else {
        cout << "User not found.\n";
    }
}

void SocialMedia::displayPosts() {
    if (!loginVerify()) {
        return;
    }

    cout << "Your posts:\n";
    for (const string& post : currentUser->posts) {
        cout << "--> " << post << endl;
    }
}

void SocialMedia::sendFriendRequest(User& sender, User& receiver) {
    if (!loginVerify()) {
        return;
    }

    if (sender.username == receiver.username) {
        cout << "You cannot send a friend request to yourself.\n";
        return;
    }

    for (User* friendUser : sender.friends) {
        if (friendUser == &receiver) {
            cout << "You are already friends with " << receiver.username << ".\n";
            return;
        }
    }

    for (User* request : sender.friendRequests) {
        if (request == &receiver) {
            cout << "There is already a friend request to/from  " << receiver.username << ".\n";
            return;
        }
    }

    cout << sender.username << " Sent a friend request to " << receiver.username << endl;
    receiver.friendRequests.push_back(&sender);
}

void SocialMedia::displayFriends() {
    if (!loginVerify()) {
        return;
    }

    currentUser->displayFriends();
}

void SocialMedia::displayFriendRequests() {
    if (!loginVerify()) {
        return;
    }

    currentUser->displayFriendRequests();
}

void SocialMedia::acceptFriendRequest(User& requester) {
    if (!loginVerify()) {
        return;
    }

    if (currentUser->username == requester.username) {
        cout << "You cannot accept your own friend request.\n";
        return;
    }

    auto it = find(currentUser->friendRequests.begin(), currentUser->friendRequests.end(), &requester);

    if (it != currentUser->friendRequests.end()) {
        currentUser->friendRequests.erase(it);
        currentUser->friends.push_back(&requester);
        requester.friends.push_back(currentUser);

        cout << "Friend request from " << requester.username << " accepted!\n";
    } 
    else {
        cout << "No friend request from " << requester.username << " found.\n";
    }
}

void SocialMedia::rejectFriendRequest(User& requester) {
    if (!loginVerify()) {
        return;
    }

    auto it = find(currentUser->friendRequests.begin(), currentUser->friendRequests.end(), &requester);

    if (it != currentUser->friendRequests.end()) {
        currentUser->friendRequests.erase(it);
        cout << "Friend request from " << requester.username << " rejected.\n";
    } else {
        cout << "No friend request from " << requester.username << " found.\n";
    }
}

void SocialMedia::displayProfile() {
    if (!loginVerify()) {
        return;
    }

    currentUser->displayProfile();
}

void SocialMedia::logout() {
    currentUser = nullptr;
    cout << "Logged out successfully...\n\n";
}

User* SocialMedia::getCurrentUser() {
    return currentUser;
}

User* SocialMedia::getsearcheduser() {
    return searcheduser;
}

class FriendUser : public User {
public:
    FriendUser(string uname, string pwd) : User(uname, pwd) {}

    void displayProfile() override {
        cout << "Friend's Profile : \n";
        User::displayProfile();
    }
};

int main() {
    SocialMedia socialMedia;
    int choice1, choice2, choice3;

    cout << "\n";
    cout.fill('-');
    cout.width(95);
    cout << "Social Media Simulation"; 
    cout.width(74);
    cout.fill('-');

    cout << "\n\n";
    do {
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice1;

        switch (choice1) {
        case 1:
            socialMedia.registerUser();
            break;
        case 2:
            if (socialMedia.login()) {
                do {
                    cout<< "\n1. Add Post\n";
                    cout << "2. Display Posts\n";
                    cout << "3. Send Friend Request\n";
                    cout << "4. Display Friends\n";
                    cout << "5. Browse Other's Profile\n";
                    cout << "6. Display Friend Requests\n";
                    cout << "7. Display Profile\n";
                    cout << "8. Logout\n";
                    cout << "Enter your choice: ";
                    cin >> choice2;

                    switch (choice2) {
                    case 1:
                        socialMedia.post();
                        break;
                    case 2:
                        socialMedia.displayPosts();
                        break;
                    case 3:
                        socialMedia.friendRequest();
                        break;
                    case 4:
                        socialMedia.displayFriends();
                        break;
                    case 5:
                        if (socialMedia.searchUser()) {
                            User* currentUser = socialMedia.getCurrentUser();
                            User* friendUser = socialMedia.getsearcheduser(); 

                            if (friendUser) {
                                friendUser->displayProfile();
                            } else {
                                cout << "Error: Searched user not found.\n";
                            }
                        }
                        break;
                    case 6:
                        do {
                            socialMedia.displayFriendRequests();
                            cout << "\n1. Accept Friend Request\n";
                            cout << "2. Reject Friend Request\n";
                            cout << "3. Exit\n";
                            cout << "Enter your choice: ";
                            cin  >> choice3;
                            switch (choice3){
                            case 1:                        
                                if (socialMedia.searchUser()) {
                                    User* requester = socialMedia.getsearcheduser();
                                    User* receiver = socialMedia.getCurrentUser();
                                    socialMedia.acceptFriendRequest(*requester);
                                }
                                break;
                            case 2:
                                if (socialMedia.searchUser()) {
                                    User* requester = socialMedia.getsearcheduser();
                                    socialMedia.rejectFriendRequest(*requester);
                                }
                                break;
                            }
                        }while (choice3!=3);                        
                    case 7:
                        socialMedia.displayProfile();
                        break;
                    case 8:
                        socialMedia.logout();
                        break;
                    default:
                        cout << "Invalid choice. Please try again.\n";
                    }
                } while (choice2 != 8);
            }
            break;
        case 3:
            cout << "\nExiting...\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice1 != 3);

    return 0;
}