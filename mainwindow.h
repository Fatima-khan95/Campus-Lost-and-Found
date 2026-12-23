#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include <QListWidget>
#include <QProgressBar>
#include <vector>
#include "item.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void addItem();       // "Submit Item" button
    void clearForm();     // "Clear" button
    void markClaimed();   // "Mark as Claimed" button
    void deleteItem();    // toolbar "Delete Item" button
    void deleteAt(int index);   // asli delete (confirmation ke saath)
    void clearClaimed();  // "Clear All Claimed" button
    void refreshTable();  // table + stats update, search/filter
    void updateButtons(); // selection ke hisaab se buttons show/hide
    void showDetails();   // double-click par poori details

private:
    std::vector<Item> items;   // saare items

    // Report form
    QLineEdit *nameEdit, *placeEdit, *finderEdit, *contactEdit, *descEdit;
    QComboBox *categoryBox;

    // Search tab
    QLineEdit *searchEdit;
    QComboBox *statusFilter;
    QTableWidget *table;
    QPushButton *claimBtn, *deleteBtn, *clearClaimedBtn;

    // Tabs / pages
    QTabWidget *tabs;
    QListWidget *recentList;      // Home page: recent items
    QTableWidget *catTable;       // Statistics page
    QProgressBar *recoveryBar;    // Statistics page

    // Dashboard cards
    QLabel *totalLabel, *availLabel, *claimedLabel;

    QWidget *buildHeader();
    QWidget *buildStats();
    QWidget *makeCard(const QString &title, QLabel *valueLabel, const QString &color);
    QWidget *buildHomeTab();
    QWidget *buildAddTab();
    QWidget *buildViewTab();
    QWidget *buildStatsTab();
    QWidget *buildHelpTab();
    QWidget *buildAboutTab();

    int currentIndex();   // selected row ka asli index (-1 agar kuch select nahi)
    void loadFromFile();
    void saveToFile();
};
#endif
