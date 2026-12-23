#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTabWidget>
#include <QFrame>
#include <QPixmap>
#include <QIcon>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QFile>
#include <QTextStream>
#include <QDate>
#include <QRegularExpression>
#include <QStatusBar>
#include <QTextBrowser>
#include <QListWidget>
#include <QProgressBar>
#include <QTimer>
#include <algorithm>

static const QString FILE_NAME = "items.txt";

// ABOUT page ki details: apni information yahan likh dein
static const QString DEVELOPER  = "Your Name";
static const QString ENROLLMENT = "01-xxxxxx-xxx";
static const QString COURSE     = "Computer Programming (CP) - Lab Project";
static const QString INSTRUCTOR = "Instructor Name";

// File mein '|' separator use hota hai, is liye user ke text se '|' hata dete hain
static QString clean(QString s)
{
    s.replace("|", "/");
    return s.trimmed();
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Campus Lost & Found - Bahria University");
    setWindowIcon(QIcon(":/logo.png"));
    resize(980, 680);

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    tabs = new QTabWidget();
    tabs->addTab(buildHomeTab(), "Home");
    tabs->addTab(buildAddTab(), "Report Found Item");
    tabs->addTab(buildViewTab(), "Search / Collect Item");
    tabs->addTab(buildStatsTab(), "Statistics");
    tabs->addTab(buildHelpTab(), "Help / FAQ");
    tabs->addTab(buildAboutTab(), "About");

    mainLayout->addWidget(buildHeader());
    mainLayout->addWidget(buildStats());
    mainLayout->addWidget(tabs, 1);
    setCentralWidget(central);

    // Bahria blue theme
    setStyleSheet(
        "QMainWindow, QWidget { background-color: #f4f8fc; font-size: 14px; }"
        "QLineEdit, QComboBox { padding: 7px; border: 1px solid #99b3cc; border-radius: 5px; background: white; }"
        "QLineEdit:focus, QComboBox:focus { border: 2px solid #1565b5; }"
        "QPushButton { background-color: #0b3d6e; color: white; padding: 9px 18px; border-radius: 6px; font-weight: bold; }"
        "QPushButton:hover { background-color: #1565b5; }"
        "QPushButton:disabled { background-color: #a9b8c7; }"
        "QTabWidget::pane { border: 1px solid #c5d5e6; border-radius: 6px; }"
        "QTabBar::tab { padding: 10px 22px; background: #dbe7f3; margin-right: 2px; border-top-left-radius: 6px; border-top-right-radius: 6px; }"
        "QTabBar::tab:selected { background: #0b3d6e; color: white; }"
        "QTableWidget { background: white; alternate-background-color: #eaf2fa; gridline-color: #d5e1ee; }"
        "QTableWidget::item:selected { background-color: #1565b5; color: white; }"
        "QHeaderView::section { background-color: #0b3d6e; color: white; padding: 6px; border: none; font-weight: bold; }"
        "QStatusBar { color: #0b3d6e; }"
        "QListWidget, QTextBrowser { background: white; border: 1px solid #c5d5e6; border-radius: 6px; padding: 4px; }"
    );

    loadFromFile();
    refreshTable();
    statusBar()->showMessage("Ready  |  Data file: " + FILE_NAME);
}

// ---------- Header (logo + title) ----------
QWidget *MainWindow::buildHeader()
{
    QWidget *header = new QWidget();
    header->setStyleSheet("background-color: #0b3d6e; border-radius: 8px;");
    QHBoxLayout *lay = new QHBoxLayout(header);

    QLabel *logo = new QLabel();
    QPixmap pix(":/logo.png");
    if (!pix.isNull())
        logo->setPixmap(pix.scaledToHeight(80, Qt::SmoothTransformation));
    logo->setStyleSheet("background: transparent;");

    QLabel *title = new QLabel("Campus Lost & Found");
    title->setStyleSheet("color: white; font-size: 26px; font-weight: bold; background: transparent;");
    QLabel *sub = new QLabel("Bahria University  |  Report what you find, collect what you lost");
    sub->setStyleSheet("color: #cfe3f7; font-size: 13px; background: transparent;");

    QVBoxLayout *textLay = new QVBoxLayout();
    textLay->addWidget(title);
    textLay->addWidget(sub);

    lay->addWidget(logo);
    lay->addLayout(textLay, 1);
    return header;
}

// ---------- Dashboard cards ----------
QWidget *MainWindow::makeCard(const QString &title, QLabel *valueLabel, const QString &color)
{
    QFrame *card = new QFrame();
    card->setObjectName("card");
    card->setStyleSheet(QString("#card { background: white; border-left: 6px solid %1; border-radius: 6px; }").arg(color));

    QLabel *t = new QLabel(title);
    t->setStyleSheet("color: #555; font-size: 12px; background: transparent;");
    valueLabel->setStyleSheet(QString("color: %1; font-size: 26px; font-weight: bold; background: transparent;").arg(color));

    QVBoxLayout *lay = new QVBoxLayout(card);
    lay->addWidget(t);
    lay->addWidget(valueLabel);
    return card;
}

QWidget *MainWindow::buildStats()
{
    totalLabel = new QLabel("0");
    availLabel = new QLabel("0");
    claimedLabel = new QLabel("0");

    QWidget *row = new QWidget();
    QHBoxLayout *lay = new QHBoxLayout(row);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(makeCard("Total Items", totalLabel, "#0b3d6e"));
    lay->addWidget(makeCard("Available", availLabel, "#1e8e3e"));
    lay->addWidget(makeCard("Claimed", claimedLabel, "#7f8c8d"));
    return row;
}

// ---------- Tab 1: item submit ----------
QWidget *MainWindow::buildAddTab()
{
    QWidget *tab = new QWidget();
    QFormLayout *form = new QFormLayout(tab);
    form->setContentsMargins(30, 20, 30, 20);
    form->setVerticalSpacing(12);

    nameEdit = new QLineEdit();
    categoryBox = new QComboBox();
    categoryBox->addItems({"Wallet", "ID Card", "Mobile", "Keys", "Bag", "Books", "Laptop / Charger", "Other"});
    placeEdit = new QLineEdit();
    descEdit = new QLineEdit();
    finderEdit = new QLineEdit();
    contactEdit = new QLineEdit();

    nameEdit->setPlaceholderText("e.g. Black wallet");
    placeEdit->setPlaceholderText("e.g. Library, Block C, Cafeteria");
    descEdit->setPlaceholderText("Optional: color, brand, special mark...");
    finderEdit->setPlaceholderText("Your name");
    contactEdit->setPlaceholderText("03xx-xxxxxxx");

    QPushButton *submitBtn = new QPushButton("Submit Item");
    QPushButton *clearBtn = new QPushButton("Clear");
    clearBtn->setStyleSheet("QPushButton { background-color: #7f8c8d; } QPushButton:hover { background-color: #95a5a6; }");
    connect(submitBtn, &QPushButton::clicked, this, &MainWindow::addItem);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearForm);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addWidget(submitBtn, 1);
    btnRow->addWidget(clearBtn);

    form->addRow("Item Name *", nameEdit);
    form->addRow("Category", categoryBox);
    form->addRow("Found At *", placeEdit);
    form->addRow("Description", descEdit);
    form->addRow("Finder Name *", finderEdit);
    form->addRow("Contact No *", contactEdit);
    form->addRow("", btnRow);
    return tab;
}

// ---------- Tab 2: search + table ----------
QWidget *MainWindow::buildViewTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *lay = new QVBoxLayout(tab);

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Search by item name, category or place...");

    statusFilter = new QComboBox();
    statusFilter->addItems({"All items", "Available only", "Claimed only"});

    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->addWidget(searchEdit, 1);
    topRow->addWidget(statusFilter);

    table = new QTableWidget();
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels({"Item", "Category", "Found At", "Date", "Finder", "Contact", "Status", "Action"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(38);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    claimBtn = new QPushButton("Mark as Claimed");
    deleteBtn = new QPushButton("Delete Item");
    clearClaimedBtn = new QPushButton("Clear All Claimed");
    const QString redStyle =
        "QPushButton { background-color: #c0392b; } QPushButton:hover { background-color: #e74c3c; }"
        "QPushButton:disabled { background-color: #d9b3ae; }";
    deleteBtn->setStyleSheet(redStyle);
    clearClaimedBtn->setStyleSheet(redStyle);
    deleteBtn->setEnabled(false);   // claimed item select hone par enable hoga

    QLabel *hint = new QLabel("Tip: double-click an item for details. Claimed items get a Delete button.");
    hint->setStyleSheet("color: #666; font-size: 12px;");

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addWidget(hint, 1);
    btnRow->addWidget(claimBtn);
    btnRow->addWidget(deleteBtn);
    btnRow->addWidget(clearClaimedBtn);

    lay->addLayout(topRow);
    lay->addWidget(table, 1);
    lay->addLayout(btnRow);

    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::refreshTable);
    connect(statusFilter, &QComboBox::currentIndexChanged, this, &MainWindow::refreshTable);
    connect(table, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateButtons);
    connect(table, &QTableWidget::cellDoubleClicked, this, &MainWindow::showDetails);
    connect(claimBtn, &QPushButton::clicked, this, &MainWindow::markClaimed);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::deleteItem);
    connect(clearClaimedBtn, &QPushButton::clicked, this, &MainWindow::clearClaimed);

    claimBtn->setEnabled(false);
    return tab;
}

// ---------- Selected row ka asli index ----------
int MainWindow::currentIndex()
{
    int row = table->currentRow();
    if (row < 0 || table->item(row, 0) == nullptr)
        return -1;
    int index = table->item(row, 0)->data(Qt::UserRole).toInt();
    if (index < 0 || index >= (int)items.size())   // item pehle hi delete ho chuka ho to
        return -1;
    return index;
}

// ---------- Add new item ----------
void MainWindow::addItem()
{
    if (nameEdit->text().trimmed().isEmpty() || placeEdit->text().trimmed().isEmpty()
        || finderEdit->text().trimmed().isEmpty() || contactEdit->text().trimmed().isEmpty())
    {
        QMessageBox::warning(this, "Missing Info", "Please fill in all the fields marked with *.");
        return;
    }

    QRegularExpression phoneRule("^[0-9+\\- ]{10,15}$");
    if (!phoneRule.match(contactEdit->text().trimmed()).hasMatch()) {
        QMessageBox::warning(this, "Invalid Contact", "Please enter a valid phone number (e.g. 0300-1234567).");
        return;
    }

    Item it;
    it.name = clean(nameEdit->text());
    it.category = categoryBox->currentText();
    it.place = clean(placeEdit->text());
    it.description = clean(descEdit->text());
    it.finder = clean(finderEdit->text());
    it.contact = clean(contactEdit->text());
    it.claimed = false;
    it.dateFound = QDate::currentDate().toString("dd-MM-yyyy");
    items.push_back(it);

    saveToFile();
    refreshTable();
    clearForm();
    statusBar()->showMessage("Item submitted: " + it.name, 4000);
    QMessageBox::information(this, "Done", "Item submitted. Thank you for helping!");
}

void MainWindow::clearForm()
{
    nameEdit->clear();
    placeEdit->clear();
    descEdit->clear();
    finderEdit->clear();
    contactEdit->clear();
    categoryBox->setCurrentIndex(0);
}

// ---------- Mark claimed ----------
void MainWindow::markClaimed()
{
    int index = currentIndex();
    if (index < 0) {
        QMessageBox::warning(this, "Select Item", "Please select an item from the table first.");
        return;
    }
    if (items[index].claimed) {
        QMessageBox::information(this, "Info", "This item is already claimed.");
        return;
    }

    bool ok = false;
    QString who = QInputDialog::getText(this, "Claim Item",
                                        "Owner's name / enrollment no:",
                                        QLineEdit::Normal, "", &ok);
    if (!ok || who.trimmed().isEmpty())
        return;

    items[index].claimed = true;
    items[index].claimedBy = clean(who);
    items[index].claimedDate = QDate::currentDate().toString("dd-MM-yyyy");

    saveToFile();
    refreshTable();
    for (int r = 0; r < table->rowCount(); r++) {          // claimed item dobara select
        if (table->item(r, 0)->data(Qt::UserRole).toInt() == index) {
            table->selectRow(r);
            break;
        }
    }
    statusBar()->showMessage("Item marked as claimed. You can now delete it from the list.", 5000);
}

// ---------- Delete (sirf claimed items) ----------
void MainWindow::deleteItem()
{
    int index = currentIndex();
    if (index < 0) {
        QMessageBox::warning(this, "Select Item", "Please select a claimed item first.");
        return;
    }
    deleteAt(index);
}

void MainWindow::deleteAt(int index)
{
    if (index < 0 || index >= (int)items.size())
        return;
    if (!items[index].claimed) {
        QMessageBox::information(this, "Info", "Only claimed items can be deleted.");
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete Item",
        "Delete \"" + items[index].name + "\" from the list?\nThis cannot be undone.",
        QMessageBox::Yes | QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    items.erase(items.begin() + index);
    saveToFile();
    refreshTable();
    statusBar()->showMessage("Item deleted.", 4000);
}

// ---------- Saare claimed items ek saath delete ----------
void MainWindow::clearClaimed()
{
    int count = 0;
    for (const Item &it : items)
        if (it.claimed) count++;

    if (count == 0) {
        QMessageBox::information(this, "Info", "There are no claimed items to clear.");
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Clear Claimed Items",
        "Delete all " + QString::number(count) + " claimed item(s) from the list?\nThis cannot be undone.",
        QMessageBox::Yes | QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    items.erase(std::remove_if(items.begin(), items.end(),
                               [](const Item &it) { return it.claimed; }),
                items.end());
    saveToFile();
    refreshTable();
    statusBar()->showMessage("Claimed items cleared.", 4000);
}

// ---------- Buttons enable/disable ----------
void MainWindow::updateButtons()
{
    int index = currentIndex();
    bool hasSelection = (index >= 0);
    bool claimed = hasSelection && items[index].claimed;

    claimBtn->setEnabled(hasSelection && !claimed);
    deleteBtn->setEnabled(claimed);   // claimed item select hone par Delete button active
}

// ---------- Details dialog ----------
void MainWindow::showDetails()
{
    int index = currentIndex();
    if (index < 0)
        return;
    const Item &it = items[index];

    QString msg = "Item: " + it.name
                + "\nCategory: " + it.category
                + "\nFound at: " + it.place
                + "\nDate reported: " + it.dateFound
                + "\nDescription: " + (it.description.isEmpty() ? "-" : it.description)
                + "\n\nFinder: " + it.finder
                + "\nContact: " + it.contact;
    if (it.claimed)
        msg += "\n\nClaimed by: " + it.claimedBy + "\nClaimed on: " + it.claimedDate;
    else
        msg += "\n\nStatus: Available";

    QMessageBox::information(this, "Item Details", msg);
}

// ---------- Table fill (search + filter + stats) ----------
void MainWindow::refreshTable()
{
    // Stats cards
    int claimedCount = 0;
    for (const Item &it : items)
        if (it.claimed) claimedCount++;
    totalLabel->setText(QString::number(items.size()));
    claimedLabel->setText(QString::number(claimedCount));
    availLabel->setText(QString::number((int)items.size() - claimedCount));

    QString key = searchEdit->text().trimmed().toLower();
    QString filter = statusFilter->currentText();
    table->blockSignals(true);   // rebuild ke dauran selection signals band
    table->setRowCount(0);

    for (size_t i = 0; i < items.size(); i++) {
        const Item &it = items[i];

        if (filter == "Available only" && it.claimed) continue;
        if (filter == "Claimed only" && !it.claimed) continue;

        QString all = (it.name + " " + it.category + " " + it.place + " " + it.description).toLower();
        if (!key.isEmpty() && !all.contains(key))
            continue;

        int row = table->rowCount();
        table->insertRow(row);

        QTableWidgetItem *first = new QTableWidgetItem(it.name);
        first->setData(Qt::UserRole, (int)i);   // asli index yaad rakhne ke liye
        table->setItem(row, 0, first);
        table->setItem(row, 1, new QTableWidgetItem(it.category));
        table->setItem(row, 2, new QTableWidgetItem(it.place));
        table->setItem(row, 3, new QTableWidgetItem(it.dateFound));
        table->setItem(row, 4, new QTableWidgetItem(it.finder));
        table->setItem(row, 5, new QTableWidgetItem(it.contact));

        QTableWidgetItem *status = new QTableWidgetItem(it.claimed ? "Claimed" : "Available");
        status->setTextAlignment(Qt::AlignCenter);
        QFont f = status->font();
        f.setBold(true);
        status->setFont(f);
        if (it.claimed) {
            status->setBackground(QColor("#e2e3e5"));
            status->setForeground(QColor("#383d41"));
        } else {
            status->setBackground(QColor("#d4edda"));
            status->setForeground(QColor("#155724"));
        }
        table->setItem(row, 6, status);

        // Claimed item ki row mein hi Delete button
        if (it.claimed) {
            QPushButton *rowDel = new QPushButton("Delete");
            rowDel->setStyleSheet(
                "QPushButton { background-color: #c0392b; padding: 4px 10px; margin: 3px; }"
                "QPushButton:hover { background-color: #e74c3c; }");
            int idx = (int)i;
            connect(rowDel, &QPushButton::clicked, this, [this, idx]() {
                QTimer::singleShot(0, this, [this, idx]() { deleteAt(idx); });
            });
            table->setCellWidget(row, 7, rowDel);
        }
    }
    table->blockSignals(false);

    // Home page: last 5 reported items
    recentList->clear();
    if (items.empty()) {
        recentList->addItem("No items reported yet.");
    } else {
        int shown = 0;
        for (int i = (int)items.size() - 1; i >= 0 && shown < 5; i--, shown++) {
            const Item &it = items[i];
            recentList->addItem(it.name + "  -  " + it.place + "  (" + it.dateFound + ")  ["
                                + (it.claimed ? "Claimed" : "Available") + "]");
        }
    }

    // Statistics page: category-wise counts + recovery rate
    catTable->setRowCount(categoryBox->count());
    for (int r = 0; r < categoryBox->count(); r++) {
        QString cat = categoryBox->itemText(r);
        int tot = 0, cl = 0;
        for (const Item &it : items) {
            if (it.category == cat) {
                tot++;
                if (it.claimed) cl++;
            }
        }
        QStringList vals = { cat, QString::number(tot), QString::number(tot - cl), QString::number(cl) };
        for (int col = 0; col < 4; col++) {
            QTableWidgetItem *cell = new QTableWidgetItem(vals[col]);
            if (col > 0) cell->setTextAlignment(Qt::AlignCenter);
            catTable->setItem(r, col, cell);
        }
    }
    recoveryBar->setValue(items.empty() ? 0 : (claimedCount * 100) / (int)items.size());

    updateButtons();
}

// ---------- Page: Home ----------
QWidget *MainWindow::buildHomeTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *lay = new QVBoxLayout(tab);
    lay->setContentsMargins(30, 20, 30, 20);

    QLabel *welcome = new QLabel("Welcome to Campus Lost & Found");
    welcome->setStyleSheet("font-size: 22px; font-weight: bold; color: #0b3d6e;");

    QLabel *steps = new QLabel(
        "<b>How it works</b><br>"
        "1. Found something on campus? Open <i>Report Found Item</i> and submit it.<br>"
        "2. Lost something? Open <i>Search / Collect Item</i> and look for it.<br>"
        "3. Contact the finder, collect your item and mark it as <i>Claimed</i>.");
    steps->setTextFormat(Qt::RichText);
    steps->setWordWrap(true);

    QPushButton *reportBtn = new QPushButton("I found something");
    QPushButton *searchBtn = new QPushButton("I lost something");
    connect(reportBtn, &QPushButton::clicked, this, [this]() { tabs->setCurrentIndex(1); });
    connect(searchBtn, &QPushButton::clicked, this, [this]() { tabs->setCurrentIndex(2); });

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addWidget(reportBtn);
    btnRow->addWidget(searchBtn);

    QLabel *recentTitle = new QLabel("<b>Recently reported</b>");
    recentList = new QListWidget();

    lay->addWidget(welcome);
    lay->addWidget(steps);
    lay->addLayout(btnRow);
    lay->addWidget(recentTitle);
    lay->addWidget(recentList, 1);
    return tab;
}

// ---------- Page: Statistics ----------
QWidget *MainWindow::buildStatsTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *lay = new QVBoxLayout(tab);
    lay->setContentsMargins(30, 20, 30, 20);

    QLabel *title = new QLabel("Category-wise Statistics");
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #0b3d6e;");

    catTable = new QTableWidget();
    catTable->setColumnCount(4);
    catTable->setHorizontalHeaderLabels({"Category", "Total", "Available", "Claimed"});
    catTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    catTable->verticalHeader()->setVisible(false);
    catTable->setAlternatingRowColors(true);
    catTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    catTable->setSelectionMode(QAbstractItemView::NoSelection);

    QLabel *rateTitle = new QLabel("Recovery rate (items returned to owners)");
    recoveryBar = new QProgressBar();
    recoveryBar->setRange(0, 100);
    recoveryBar->setFormat("%p% returned");
    recoveryBar->setStyleSheet(
        "QProgressBar { border: 1px solid #99b3cc; border-radius: 5px; text-align: center; background: white; height: 24px; }"
        "QProgressBar::chunk { background-color: #1e8e3e; border-radius: 4px; }");

    lay->addWidget(title);
    lay->addWidget(catTable, 1);
    lay->addWidget(rateTitle);
    lay->addWidget(recoveryBar);
    return tab;
}

// ---------- Page: Help / FAQ ----------
QWidget *MainWindow::buildHelpTab()
{
    QTextBrowser *help = new QTextBrowser();
    help->setHtml(
        "<h2 style='color:#0b3d6e;'>Help / FAQ</h2>"
        "<h3>I found an item. What should I do?</h3>"
        "<p>Go to <b>Report Found Item</b>, fill in the details (name, place, your contact) and press <b>Submit Item</b>. "
        "Please keep the item safe until its owner contacts you.</p>"
        "<h3>I lost something. How do I find it?</h3>"
        "<p>Open <b>Search / Collect Item</b> and type the item name, category or place in the search box. "
        "Use the filter to show only available items. Double-click an item to see full details and the finder's contact number.</p>"
        "<h3>How do I mark an item as returned?</h3>"
        "<p>Select the item in the table and press <b>Mark as Claimed</b>. Enter the owner's name or enrollment number.</p>"
        "<h3>How do I delete an item?</h3>"
        "<p>Only claimed items can be deleted. Every claimed item has a red <b>Delete</b> button in its row. You can also select it and press <b>Delete Item</b>. "
        "To remove all claimed items at once, press <b>Clear All Claimed</b>.</p>"
        "<h3>Where is my data saved?</h3>"
        "<p>All records are saved automatically in the file <b>items.txt</b>, so nothing is lost when you close the app.</p>"
        "<h3>Tips</h3>"
        "<ul><li>Write a short description (color, brand, special mark) to help owners identify the item.</li>"
        "<li>Hand over valuable items (wallet, mobile, ID card) to the security office as well.</li></ul>");
    return help;
}

// ---------- Page: About ----------
QWidget *MainWindow::buildAboutTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *lay = new QVBoxLayout(tab);
    lay->setContentsMargins(30, 20, 30, 20);

    QLabel *logo = new QLabel();
    QPixmap pix(":/logo.png");
    if (!pix.isNull())
        logo->setPixmap(pix.scaledToHeight(110, Qt::SmoothTransformation));
    logo->setAlignment(Qt::AlignCenter);

    QLabel *info = new QLabel(
        "<h2 style='color:#0b3d6e;'>Campus Lost & Found</h2>"
        "<p>A simple desktop application that helps students of Bahria University "
        "report found items and recover their lost belongings.</p>"
        "<p><b>Version:</b> 2.0<br>"
        "<b>Course:</b> " + COURSE + "<br>"
        "<b>Developed by:</b> " + DEVELOPER + "<br>"
        "<b>Enrollment No:</b> " + ENROLLMENT + "<br>"
        "<b>Instructor:</b> " + INSTRUCTOR + "<br>"
        "<b>University:</b> Bahria University, Pakistan</p>"
        "<p><b>Built with:</b> C++ and Qt (Widgets). Data is stored in a text file.</p>");
    info->setTextFormat(Qt::RichText);
    info->setWordWrap(true);
    info->setAlignment(Qt::AlignCenter);

    lay->addStretch();
    lay->addWidget(logo);
    lay->addWidget(info);
    lay->addStretch();
    return tab;
}

// ---------- File handling ----------
void MainWindow::saveToFile()
{
    QFile file(FILE_NAME);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;
    QTextStream out(&file);
    for (const Item &it : items) {
        out << it.name << "|" << it.category << "|" << it.place << "|"
            << it.finder << "|" << it.contact << "|" << (it.claimed ? 1 : 0) << "|"
            << it.dateFound << "|" << it.description << "|"
            << it.claimedBy << "|" << it.claimedDate << "\n";
    }
}

void MainWindow::loadFromFile()
{
    QFile file(FILE_NAME);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QStringList p = in.readLine().split("|");
        if (p.size() < 6) continue;   // purani 6-field files bhi chal jati hain

        auto get = [&](int i) { return i < p.size() ? p[i] : QString(); };

        Item it;
        it.name = get(0);
        it.category = get(1);
        it.place = get(2);
        it.finder = get(3);
        it.contact = get(4);
        it.claimed = (get(5) == "1");
        it.dateFound = get(6);
        it.description = get(7);
        it.claimedBy = get(8);
        it.claimedDate = get(9);
        items.push_back(it);
    }
}
