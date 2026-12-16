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
#include <QScrollArea>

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

class CodeLandWindow : public QWidget {
    protected :
    void resizeEvent(QResizeEvent* event) override {
        QWidget::resizeEvent(event);

        QWidget *target = this->findChild<QPushButton*>("TransCover");
        if (target){
            delete target;
        }
    }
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
    CodeLandWindow* window = new CodeLandWindow();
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

    AddCString(&ButtonNames, (char*)"File");

    AddCString(&ButtonNames, (char*)"Edit");

    AddCString(&ButtonNames, (char*)"Selection");

    AddCString(&ButtonNames, (char*)"Terminal");

    AddCString(&ButtonNames, (char*)"Help");

    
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
                QPushButton *TransparentCover = new QPushButton(window);
                TransparentCover->setObjectName("TransCover");
                TransparentCover->setGeometry(0, 0, window->width(), window->height());

                TransparentCover->show();

                QObject::connect(TransparentCover, &QPushButton::clicked, [TransparentCover](){
                    TransparentCover->deleteLater();
                });


                QWidget *FileMenu = new QWidget(TransparentCover);

                QScrollArea* ScrollArea = new QScrollArea(FileMenu);
                ScrollArea->setWidgetResizable(1);
                ScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

                int height = (window->height() > (450 + 60)) ? (450) : (window->height() - 60);

                FileMenu->setGeometry(10, 60, 200, height);
                FileMenu->setObjectName("FileMenu");
                
                QWidget *FileMenuContent = new QWidget(FileMenu);
                FileMenuContent->setObjectName("FileMenuContent");

                QVBoxLayout *FileMenuLayout = new QVBoxLayout(FileMenu);
                QVBoxLayout *FileMenuContentLayout = new QVBoxLayout(FileMenuContent);


                StringList FileMenuButtons = CreateStringList();
                AddCString(&FileMenuButtons, (char*)"New Text File");
                AddCString(&FileMenuButtons, (char*)"New File...");


                AddCString(&FileMenuButtons, (char*)"Sect");


                AddCString(&FileMenuButtons, (char*)"Open File");
                AddCString(&FileMenuButtons, (char*)"Open Folder");

                AddCString(&FileMenuButtons, (char*)"Sect");

                AddCString(&FileMenuButtons, (char*)"Save");
                AddCString(&FileMenuButtons, (char*)"Save As...");


                String BtnClass = CreateString((char*)"file-item");

                size_t i = 0;
                while (i < FileMenuButtons.length){
                    if (StringAndCStrEqual(*FileMenuButtons.data[i], (char*)"Sect")){
                        QWidget *Splitter = new QWidget(FileMenu);

                        QVBoxLayout *SplitterLayout = new QVBoxLayout(Splitter);

                        SplitterLayout->setContentsMargins(0, 0, 0, 0);
                        SplitterLayout->setAlignment(Qt::AlignCenter);

                        QWidget *SplitterLine = new QWidget(Splitter);
                        SplitterLine->setFixedHeight(2);
                        SplitterLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                        SplitterLine->setProperty("class", "splitter");

                        SplitterLayout->addWidget(SplitterLine);

                        FileMenuContentLayout->addWidget(Splitter);
                    } else {
                        Button Btn (FileMenu, *FileMenuButtons.data[i]);
                        Btn.btn->setFixedHeight(55);
                        Btn.SetClass(BtnClass);

                        FileMenuContentLayout->addWidget(Btn.btn);
                    }
                    i++;
                }

                FreeString(&BtnClass);

                FreeStringList(&FileMenuButtons);

                FileMenuLayout->addLayout(FileMenuContentLayout);

                ScrollArea->setWidget(FileMenuContent);
                FileMenuLayout->addWidget(ScrollArea);

                OpenedMenu = MenuFile;

                FileMenu->show();
                FileMenu->raise();
            }
            
            
            
        });
        

    }
    FreeStringList(&ButtonNames);

    FreeString(&ButtonClassStr);

    QWidget *MainEditor = new QWidget(window);
    QHBoxLayout *MainEditorLayout = new QHBoxLayout(MainEditor);

    QWidget *Files = new QWidget(MainEditor);
    QVBoxLayout *FileLayout = new QVBoxLayout(Files);

    MainEditorLayout->addWidget(Files);

    StringList lst = ListFiles((char*)"./");
    String BtnClass = CreateString((char*)"file");
    if (!CheckString(BtnClass)) {
        printf("Could not allocate memory\n");
        exit(EXIT_FAILURE);
    }
    size_t i = 0;
    while (i < lst.length){

        String FullPath = CreateString((char*)"./");
        if (!CheckString(FullPath)){
            printf("Could not allocate memory\n");
            exit(EXIT_FAILURE);
        }
        if (!AppendCharArrayToString(&FullPath, lst.data[i]->content)){
            printf("Could not allocate memory\n");
            exit(EXIT_FAILURE);
        }

        if (IsDirectory(FullPath.content)){
            printf("YES\n");
        } else {
            printf("NO\n");
        }

        FreeString(&FullPath);

        Button CurrentFile (Files, *lst.data[i]);
        CurrentFile.SetClass(BtnClass);

        FileLayout->addWidget(CurrentFile.btn);
        i++;
    }

    FreeString(&BtnClass);
    FreeStringList(&lst);

    Layout->addWidget(TopBar);
    Layout->addWidget(MainEditor);
    
    // showing window
    window->show();

    return app.exec();
}