#ifndef ITEM_H
#define ITEM_H
#include <QString>

// Ek item ki saari information yahan store hoti hai
struct Item {
    QString name;         // item ka naam (e.g. Black Wallet)
    QString category;     // category (Wallet, ID Card, ...)
    QString place;        // kahan mila
    QString finder;       // jisne dhunda uska naam
    QString contact;      // finder ka contact number
    bool claimed = false; // owner ne le liya ya nahi
    QString dateFound;    // kis din report hua
    QString description;  // extra details (color, brand, ...)
    QString claimedBy;    // kis ne claim kiya (naam / enrollment)
    QString claimedDate;  // kis din claim hua
};
#endif
