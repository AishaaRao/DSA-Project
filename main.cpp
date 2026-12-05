
#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QComboBox>
#include <QFrame>
#include <QFont>
#include <QColor>
#include <QLineEdit>

#include "GSRMS_Red_DevCpp_Updated.cpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    GSRMS system;

    QMainWindow window;
    window.setWindowTitle("GSRMS - Government Service Request Management System");
    window.resize(1100, 700);

    QWidget *central = new QWidget;
    window.setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    QWidget *sidebar = new QWidget;
    sidebar->setFixedWidth(230);
    sidebar->setStyleSheet("background-color: #172B4D;");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

    QLabel *logo = new QLabel("GSRMS");
    logo->setStyleSheet(
        "color:white;font-size:30px;font-weight:bold;padding:20px;"
    );

    QLabel *subtitle = new QLabel("Government Services");
    subtitle->setStyleSheet("color:#B8C7DC;font-size:13px;padding-left:20px;");

    sideLayout->addWidget(logo);
    sideLayout->addWidget(subtitle);
    sideLayout->addSpacing(30);

    QWidget *content = new QWidget;
    content->setStyleSheet("background-color:#F3F6FA;");

    QVBoxLayout *contentLayout = new QVBoxLayout(content);

    QLabel *heading = new QLabel("Dashboard");
    heading->setStyleSheet(
        "font-size:27px;font-weight:bold;color:#172B4D;"
    );

    QLabel *description = new QLabel(
        "Government Service Request Management System"
    );
    description->setStyleSheet("color:#667085;font-size:14px;");

    QTextEdit *output = new QTextEdit;
    output->setReadOnly(true);
    output->setStyleSheet(
        "background:white;"
        "border:1px solid #DCE3ED;"
        "border-radius:8px;"
        "padding:15px;"
        "font-size:14px;"
        "color:#263445;"
    );

    contentLayout->addWidget(heading);
    contentLayout->addWidget(description);
    contentLayout->addSpacing(15);
    contentLayout->addWidget(output);

    QString buttonStyle =
        "QPushButton {"
        "background-color:#FFFFFF;"
        "color:#172B4D;"
        "border:1px solid #DCE3ED;"
        "border-radius:6px;"
        "padding:12px;"
        "text-align:left;"
        "font-size:14px;"
        "}"
        "QPushButton:hover {"
        "background-color:#DCEBFF;"
        "}"
        "QPushButton:pressed {"
        "background-color:#B8D5F5;"
        "}";

    QString sideButtonStyle =
        "QPushButton {"
        "background-color:#172B4D;"
        "color:white;"
        "border:none;"
        "border-radius:5px;"
        "padding:12px;"
        "text-align:left;"
        "font-size:14px;"
        "}"
        "QPushButton:hover {"
        "background-color:#29466D;"
        "}";

    QPushButton *home = new QPushButton("  Home Dashboard");
    QPushButton *registerBtn = new QPushButton("  Register Citizen");
    QPushButton *submitBtn = new QPushButton("  Submit Complaint");
    QPushButton *citizensBtn = new QPushButton("  View Citizens");
    QPushButton *requestsBtn = new QPushButton("  View Requests");
    QPushButton *updateBtn = new QPushButton("  Update Status");
    QPushButton *searchBtn = new QPushButton("  Search Request");
    QPushButton *reportBtn = new QPushButton("  Summary Report");
    QPushButton *saveBtn = new QPushButton("  Save Records");
    QPushButton *loadBtn = new QPushButton("  Load Records");
    QPushButton *exitBtn = new QPushButton("  Exit");

    QPushButton *buttons[] = {
        home, registerBtn, submitBtn, citizensBtn,
        requestsBtn, updateBtn, searchBtn, reportBtn,
        saveBtn, loadBtn, exitBtn
    };

    for (int i = 0; i < 11; i++) {
        buttons[i]->setStyleSheet(sideButtonStyle);
        sideLayout->addWidget(buttons[i]);
    }

    sideLayout->addStretch();

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content);

    home->setFixedHeight(42);
    registerBtn->setFixedHeight(42);
    submitBtn->setFixedHeight(42);
    citizensBtn->setFixedHeight(42);
    requestsBtn->setFixedHeight(42);
    updateBtn->setFixedHeight(42);
    searchBtn->setFixedHeight(42);
    reportBtn->setFixedHeight(42);
    saveBtn->setFixedHeight(42);
    loadBtn->setFixedHeight(42);
    exitBtn->setFixedHeight(42);

    home->setStyleSheet(buttonStyle);

    QObject::connect(home, &QPushButton::clicked, [&]() {
        output->setText(
            "WELCOME TO GSRMS\n\n"
            "Government Service Request Management System\n\n"
            "Use the sidebar to manage citizens and complaints.\n\n"
            "Available Features:\n"
            "- Citizen Registration\n"
            "- Complaint Submission\n"
            "- Request Management\n"
            "- Status Updates\n"
            "- Request Searching\n"
            "- Summary Reports\n"
            "- File Management"
        );
    });

    QObject::connect(registerBtn, &QPushButton::clicked, [&]() {
        bool ok;

        QString name = QInputDialog::getText(
            &window, "Register Citizen", "Citizen Name:",
            QLineEdit::Normal, "", &ok
        );

        if (!ok) return;

        QString phone = QInputDialog::getText(
            &window, "Register Citizen", "Phone Number:",
            QLineEdit::Normal, "", &ok
        );

        if (!ok) return;

        QString address = QInputDialog::getText(
            &window, "Register Citizen", "Address:",
            QLineEdit::Normal, "", &ok
        );

        if (!ok) return;

        string message;

        bool result = system.registerCitizenGUI(
            name.toStdString(),
            phone.toStdString(),
            address.toStdString(),
            message
        );

        QMessageBox::information(
            &window, result ? "Success" : "Error",
            QString::fromStdString(message)
        );

        output->setPlainText(
            QString::fromStdString(system.citizensTextGUI())
        );
    });

    QObject::connect(submitBtn, &QPushButton::clicked, [&]() {
        bool ok;

        int citizenId = QInputDialog::getInt(
            &window, "Submit Complaint", "Citizen ID:",
            1001, 1, 1000000000, 1, &ok
        );

        if (!ok) return;

        QStringList categories = {
            "Road Maintenance",
            "Water Supply",
            "Sanitation",
            "Streetlights",
            "Civil Registration"
        };

        QString category = QInputDialog::getItem(
            &window, "Category", "Select Category:",
            categories, 0, false, &ok
        );

        if (!ok) return;

        QString description = QInputDialog::getText(
            &window, "Complaint", "Complaint Description:",
            QLineEdit::Normal, "", &ok
        );

        if (!ok) return;

        QStringList priorities = {
            "Critical", "High", "Medium", "Low"
        };

        QString priority = QInputDialog::getItem(
            &window, "Priority", "Select Priority:",
            priorities, 1, false, &ok
        );

        if (!ok) return;

        int categoryNumber = categories.indexOf(category) + 1;
        int priorityNumber = priorities.indexOf(priority) + 1;

        string message;

        bool result = system.submitRequestGUI(
            citizenId,
            categoryNumber,
            description.toStdString(),
            priorityNumber,
            message
        );

        QMessageBox::information(
            &window, result ? "Success" : "Error",
            QString::fromStdString(message)
        );

        output->setPlainText(
            QString::fromStdString(system.requestsTextGUI())
        );
    });

    QObject::connect(citizensBtn, &QPushButton::clicked, [&]() {
        output->setPlainText(
            "REGISTERED CITIZENS\n\n" +
            QString::fromStdString(system.citizensTextGUI())
        );
    });

    QObject::connect(requestsBtn, &QPushButton::clicked, [&]() {
        output->setPlainText(
            "ALL SERVICE REQUESTS\n\n" +
            QString::fromStdString(system.requestsTextGUI())
        );
    });

    QObject::connect(updateBtn, &QPushButton::clicked, [&]() {
        bool ok;

        int id = QInputDialog::getInt(
            &window, "Update Status", "Enter Request ID:",
            5001, 1, 1000000000, 1, &ok
        );

        if (!ok) return;

        QStringList statuses = {
            "Pending", "In Progress", "Resolved", "Rejected"
        };

        QString status = QInputDialog::getItem(
            &window, "Update Status", "Select New Status:",
            statuses, 0, false, &ok
        );

        if (!ok) return;

        string message;

        bool result = system.updateStatusGUI(
            id, statuses.indexOf(status) + 1, message
        );

        QMessageBox::information(
            &window, result ? "Success" : "Error",
            QString::fromStdString(message)
        );

        output->setPlainText(
            QString::fromStdString(system.requestsTextGUI())
        );
    });

    QObject::connect(searchBtn, &QPushButton::clicked, [&]() {
        bool ok;

        int id = QInputDialog::getInt(
            &window, "Search Request", "Enter Request ID:",
            5001, 1, 1000000000, 1, &ok
        );

        if (!ok) return;

        output->setPlainText(
            "SEARCH RESULT\n\n" +
            QString::fromStdString(system.searchRequestGUI(id))
        );
    });

    QObject::connect(reportBtn, &QPushButton::clicked, [&]() {
        output->setPlainText(
            QString::fromStdString(system.reportTextGUI())
        );
    });

    QObject::connect(saveBtn, &QPushButton::clicked, [&]() {
        system.saveData();

        QMessageBox::information(
            &window, "Save Records",
            "Records saved. Check the application output if an error occurs."
        );
    });

    QObject::connect(loadBtn, &QPushButton::clicked, [&]() {
        system.loadData();

        output->setPlainText(
            "DATA LOADED\n\n" +
            QString::fromStdString(system.requestsTextGUI())
        );
    });

    QObject::connect(exitBtn, &QPushButton::clicked, [&]() {
        window.close();
    });

    output->setText(
        "WELCOME TO GSRMS\n\n"
        "Government Service Request Management System\n\n"
        "Select an option from the sidebar to begin."
    );

    window.show();

    return app.exec();
}
