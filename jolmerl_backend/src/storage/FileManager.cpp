#include "FileManager.h"
#include<filesystem>
#include<fstream>
#include<utility>
#include<stdexcept>

using namespace std;

namespace jolmerl{
    void require(bool valid, const char* message){
        if(!valid){
            throw invalid_argument(message);
        }
    }

    vector<string> splitLine(const string& line, char delimiter = '|'){
        vector<string> tokens;
        stringstream ss(line);
        string item;
        while(getline(ss, item, delimiter)){
            tokens.push_back(item);
        }
        if(!line.empty() && line.back() == delimiter){
            tokens.push_back("");
        }
        return tokens;
    }

    FileManager::FileManager(string dataDir){
        if(dataDir.empty()){
            throw invalid_argument("FileManager dataDir must not be empty");
        }
        dataDir_ = dataDir;
    }

    vector<Book> FileManager::loadBooks() const{
        vector<Book> books;
        ifstream in(dataDir_ + "/books.txt");
        if(!in.is_open()){
            return books;
        }

        string line;
        while(getline(in, line)){
            if(line.find_first_not_of("\t\r\t") == line.npos){
                continue;
            }
            vector<string> parts = splitLine(line, '|');
            if(parts.size() < 10){
                continue;
            }

            books.emplace_back(
                stoi(parts[0]),
                parts[1],
                parts[2],
                parts[3],
                parts[4],
                parts[5],
                stoi(parts[6]),
                stoi(parts[7]),
                stoi(parts[8]),
                parts[9]
            );
        }
        return books;
    }

    void FileManager::saveBooks(const vector<Book>& books) const{
        filesystem::create_directories(dataDir_);
        ofstream out(dataDir_ + "/books.txt", ios::trunc);
        if(!out.is_open()){
            throw runtime_error("Failed to open books.txt for writing");
        }

        for(const auto& book : books ){
            out << book.id() << '|'
                << book.title() << '|'
                << book.author() << '|'
                << book.category() << '|'
        }
    }
    
}
