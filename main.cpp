// C includes
#include <stdio.h>
#include <stdlib.h>
extern "C" {
    #include <strings/cdstring.h>
    #include <files/files.h>
    #include <lists/lists.h>
}

// QT Includes
#include <QApplication>
#include <QPushButton>
#include <QString>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QObject>
#include <QDesktopServices>
#include <QUrl>
#include <QPainter>

#define URL "https://github.com/yasin2343jaberynsar/CodeLand"

class Button {
    public:
    QPushButton *btn;
    
    Button(QWidget *window, String text) {
        QString str = QString::fromUtf8(text.content);
        btn = new QPushButton(str, window);

    };
    void Text(String text){
        QString str = QString::fromUtf8(text.content);
        btn->setText(str);
    };
    void SetName(String text){
        QString str = QString::fromUtf8(text.content);
        btn->setObjectName(str);
    };
    void SetClass(String text){
        QString ClassName = QString::fromUtf8(text.content);
        btn->setProperty("class", ClassName);
    }
};

enum Menu {
    MenuClosed = 0,
    MenuFile = 1,
    MenuEdit = 2,
    MenuSelection = 3,
    MenuTerminal = 4,
    MenuHelp = 5
};

int main(int argc, char **argv){

    int OpenedMenu = MenuClosed;

    // creating the QApplication instance
    QApplication app (argc, argv);

    // loading the styles

    File styles = ReadFile((char*)"styles/main.qss");

    if (CheckFile(styles)){
        QString QssFile = QString::fromUtf8(styles.content.content);
        app.setStyleSheet(QssFile);
        FreeFile(&styles);
    } else {
        printf("\033[31mCould not load styles\033[0m\n");
        
        return EXIT_FAILURE;
    }

    // creating window
    QWidget* window = new QWidget();
    window->setWindowTitle("CodeLand");
    window->resize(800, 600);
    

    // app Layout
    QVBoxLayout* Layout = new QVBoxLayout(window);
    
    QWidget* TopBar = new QWidget();
    TopBar->setObjectName("top-bar");
    TopBar->setMaximumHeight(50);
    QHBoxLayout* TopBarLayout = new QHBoxLayout(TopBar);

    QWidget* TopBarItems = new QWidget();
    QHBoxLayout* TopBarItemsLayout = new QHBoxLayout(TopBarItems);

    TopBarItems->setMaximumWidth(600);

    TopBarLayout->addWidget(TopBarItems);
    TopBarLayout->addStretch();


    Layout->setContentsMargins(0, 0, 0, 0);
    
    TopBarLayout->setSpacing(10);

    StringList ButtonNames = CreateStringList();

    String Str1 = CreateString((char*)"File");
    AddString(&ButtonNames, &Str1);

    String Str2 = CreateString((char*)"Edit");
    AddString(&ButtonNames, &Str2);

    String Str3 = CreateString((char*)"Selection");
    AddString(&ButtonNames, &Str3);

    String Str4 = CreateString((char*)"Terminal");
    AddString(&ButtonNames, &Str4);

    String Str5 = CreateString((char*)"Help");
    AddString(&ButtonNames, &Str5);
    
    // buttons
    String ButtonClassStr = CreateString((char*)"item-top-bar");
    if (!CheckString(ButtonClassStr)){
        printf("\033[31mCould not allocate memory\033[0m\n");
        exit(EXIT_FAILURE);
    }

    QPushButton* Logo = new QPushButton("", TopBar);
    Logo->setProperty("class", "item-top-bar");
    QIcon icon ("assets/icon.png");
    Logo->setIcon(icon);
    Logo->setIconSize(QSize(32, 32));

    Logo->setMaximumWidth(120);

    TopBarItemsLayout->addWidget(Logo);

    QObject::connect(Logo, &QPushButton::clicked, [](){
        QDesktopServices::openUrl(QUrl(URL));
    });

    
    for (int i=0; i<ButtonNames.length; i++){
        Button Btn (TopBar, *ButtonNames.data[i]);
        Btn.SetClass(ButtonClassStr);
        Btn.SetName(*ButtonNames.data[i]);
        Btn.btn->setMaximumWidth(120);
        TopBarItemsLayout->addWidget(Btn.btn);

        QObject::connect(Btn.btn, &QPushButton::clicked, [i, &window, &OpenedMenu](){
            if (i == 0){
                if (OpenedMenu == MenuFile){
                    QWidget *target = window->findChild<QWidget*>("FileMenu");
                    if (target){
                        delete target;
                    }
                    OpenedMenu = MenuClosed;
                } else {

                    QWidget *FileMenu = new QWidget();
                    FileMenu->setParent(window);

                    int height = (window->height() > (450 + 60)) ? (450) : (window->height() - 60);

                    FileMenu->setGeometry(10, 60, 200, height);
                    FileMenu->setObjectName("FileMenu");

                    OpenedMenu = MenuFile;

                    FileMenu->show();
                    FileMenu->raise();
                }
            }
        });
        

    }
    FreeStringList(&ButtonNames);

    FreeString(&ButtonClassStr);



    Layout->addWidget(TopBar);
    

    Layout->addWidget(new QWidget());

    
    // showing window
    window->show();

    return app.exec();
}