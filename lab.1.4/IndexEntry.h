#ifndef INDEXENTRY_H
#define INDEXENTRY_H

#include <string>

const int MAX_BOOK_PAGES = 1000;
const int MAX_PAGES_PER_WORD = 10;

class IndexEntry {
private:
    std::string word;
    int pagesSet[MAX_BOOK_PAGES];

    int countPages() const;

public:
    bool Init(const std::string& w, const int* pageArray, int size);
    void Read();

    void Display() const;
    std::string toString() const;

    std::string getWord() const;
    int getPageCount() const;
    bool hasPage(int pageNum) const;

    bool setWord(const std::string& w);
    bool addPage(int pageNum);
    bool removePage(int pageNum);
};

#endif