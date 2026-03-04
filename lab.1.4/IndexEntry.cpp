#include "IndexEntry.h"
#include <iostream>
#include <sstream>
using namespace std;

int IndexEntry::countPages() const {
    int count = 0;
    for (int i = 0; i < MAX_BOOK_PAGES; ++i) {
        if (pagesSet[i] == 1) {
            count++;
        }
    }
    return count;
}

string IndexEntry::getWord() const { return word; }

int IndexEntry::getPageCount() const { return countPages(); }

bool IndexEntry::hasPage(int pageNum) const {
    if (pageNum < 1 || pageNum >= MAX_BOOK_PAGES) return false;
    return pagesSet[pageNum] == 1;
}

bool IndexEntry::setWord(const string& w) {
    if (w.empty()) {
        return false;
    }
    word = w;
    return true;
}

bool IndexEntry::addPage(int pageNum) {
    if (pageNum < 1 || pageNum >= MAX_BOOK_PAGES) return false;
    if (pagesSet[pageNum] == 1) return true;
    if (countPages() >= MAX_PAGES_PER_WORD) return false;

    pagesSet[pageNum] = 1;
    return true;
}

bool IndexEntry::removePage(int pageNum) {
    if (pageNum < 1 || pageNum >= MAX_BOOK_PAGES) return false;
    if (pagesSet[pageNum] == 0) return false;

    pagesSet[pageNum] = 0;
    return true;
}

bool IndexEntry::Init(const string& w, const int* pageArray, int size) {
    if (!setWord(w)) return false;

    for (int i = 0; i < MAX_BOOK_PAGES; ++i) {
        pagesSet[i] = 0;
    }

    int added = 0;
    for (int i = 0; i < size; ++i) {
        if (addPage(pageArray[i])) {
            added++;
        }
    }
    return added > 0;
}

void IndexEntry::Read() {
    string w;
    cout << "Введіть слово для покажчика: ";
    cin >> w;

    while (!setWord(w)) {
        cout << "Помилка! Слово не може бути порожнім. Введіть знову: ";
        cin >> w;
    }

    for (int i = 0; i < MAX_BOOK_PAGES; ++i) {
        pagesSet[i] = 0;
    }

    int pagesToInput;
    cout << "Скільки сторінок додати (від 1 до 10)? ";
    cin >> pagesToInput;

    while (pagesToInput < 1 || pagesToInput > MAX_PAGES_PER_WORD) {
        cout << "Помилка! Кількість має бути від 1 до 10. Введіть знову: ";
        cin >> pagesToInput;
    }

    for (int i = 0; i < pagesToInput; ++i) {
        int p;
        cout << "Введіть номер сторінки #" << i + 1 << ": ";
        cin >> p;

        if (!addPage(p)) {
            cout << "Помилка додавання (неправильний номер або дублікат). Спробуйте іншу сторінку.\n";
            i--;
        }
    }
}

void IndexEntry::Display() const {
    cout << toString() << endl;
}

string IndexEntry::toString() const {
    stringstream ss;
    ss << "Слово: '" << word << "' | Сторінки: ";

    int currentCount = countPages();

    if (currentCount == 0) {
        ss << "(немає сторінок)";
    }
    else {
        bool first = true;
        for (int i = 1; i < MAX_BOOK_PAGES; ++i) {
            if (pagesSet[i] == 1) {
                if (!first) ss << ", ";
                ss << i;
                first = false;
            }
        }
    }
    return ss.str();
}