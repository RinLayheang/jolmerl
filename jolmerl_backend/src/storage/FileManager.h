#pragma once
#include"../models/Book.h"
#include"../models/User.h"
#include<utility>
#include<vector>
using namespace std;

namespace jolmerl{
class FileManager{
public:
    FileManager(string dataDir = "data");

    vector<Book> loadBooks() const;
    void saveBooks(const vector<Book>& books) const;

    vector<User> loadUsers() const;
    void saveUsers(const vector<User>& users) const;

    vector<int> loadPlaylist(int userId) const;
    void savePlaylist(int userId, const vector<int>& bookIds) const;

    vector<pair<int, int>> loadHistory(int userId) const;
    void saveHistory(int userId, const vector<pair<int, int>>& entries) const;\
    
private:
    string dataDir_;
};

}
