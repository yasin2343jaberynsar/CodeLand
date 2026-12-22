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
#include <QLineEdit>
#include <QLabel>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>

#define URL "https://github.com/yasin2343jaberynsar/CodeLand"

enum Menu {
    MenuClosed = 0,
    MenuFile = 1,
    MenuEdit = 2,
    MenuSelection = 3,
    MenuTerminal = 4,
    MenuHelp = 5
};

typedef struct {
    QPushButton* Button;
    int type;
} FileItem;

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

class Editor : public QWidget {
    private:
    StringList buffer = CreateStringList(); // dont forget to free
    size_t currentLine = 1;
    size_t lineIndex = 0;
    public:
    Editor(QWidget* parent = nullptr) : QWidget(parent) {
        setFocusPolicy(Qt::StrongFocus);
        AddCString(&buffer, (char*)"");
    };
    ~Editor(){
        FreeStringList(&buffer);
    };
    protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.fillRect(rect(), QColor("#1e1e1e"));
        p.setPen(Qt::white);
        
        int i = 0;
        int y = 20;

        while (i < (int)buffer.length){
            String lineNumber = IntToString(i+1);
            if (!CheckString(lineNumber)){
                printf("Fatal : could not render text\n");
                exit(EXIT_FAILURE);
            }

            if (!AppendCharArrayToString(&lineNumber, (char*)" - ")){
                printf("Fatal : could not render text\n");
                exit(EXIT_FAILURE);
            }

            if (!AppendToString(&lineNumber, buffer.data[i])){
                printf("Fatal : could not render text\n");
                exit(EXIT_FAILURE);
            }

            QString str = QString::fromUtf8(lineNumber.content);
            p.drawText(20, y, str);
            y = y + 20;
            i++;

            FreeString(&lineNumber);
        }
    };
    void keyPressEvent(QKeyEvent* key) override {
        QString txt = key->text();
        if (key->key() == Qt::Key_Enter || key->key() == Qt::Key_Return){
            currentLine++;
            String *cutted = (String*)malloc(sizeof(String));
            *cutted = CreateString((char*)"");
            size_t i = 0;
            while (buffer.data[currentLine-2]->content[i + lineIndex] != '\0'){
                AppendCharToString(cutted, buffer.data[currentLine-2]->content[i + lineIndex]);
                i++;
            }
            buffer.data[currentLine-2]->content[lineIndex] = '\0';
            buffer.data[currentLine-2]->length = lineIndex;
            lineIndex = cutted->length;
            InsertString(&buffer, cutted, currentLine-1);


        } else if (key->key() == Qt::Key_Left) {
            if (!(currentLine == 1 && lineIndex == 0)) {
                if (lineIndex == 0){
                    currentLine--;
                    lineIndex = buffer.data[currentLine-1]->length;
                } else if (lineIndex > 0){
                    lineIndex--;
                }
            }
        } else if (key->key() == Qt::Key_Right) {
            if (!(currentLine == buffer.length && lineIndex == buffer.data[currentLine-1]->length)) {
                if (lineIndex < buffer.data[currentLine-1]->length){
                    lineIndex++;
                } else if (lineIndex == buffer.data[currentLine-1]->length){
                    currentLine++;
                    lineIndex = 0;
                }
            }
        } else if (key->key() == Qt::Key_Down) {
            if (!(currentLine == buffer.length)) {
                currentLine++;
                lineIndex = buffer.data[currentLine - 1]->length;
            }
        } else if (key->key() == Qt::Key_Up) {
            if (!(currentLine == 1)) {
                currentLine--;
                lineIndex = buffer.data[currentLine - 1]->length;
            }
        } else if (key->key() == Qt::Key_Backspace) {
            if (!(currentLine == 1 && lineIndex == 0)){
                if (lineIndex == 0) {
                    if (buffer.data[currentLine-1]->length > 0){

                    }
                }
                DeleteCharacter(buffer.data[currentLine-1], lineIndex-1);
                lineIndex--;
            }
        } else if (!txt.isEmpty() && txt != "\n"){
            QByteArray b = txt.toUtf8();

            InsertCharacter(buffer.data[currentLine-1], lineIndex, b.at(0));
            lineIndex++;
            fflush(stdout);
        }
        
        update();
    };
    void mousePressEvent(QMouseEvent* mouse) override { };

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
        QPushButton *Btn = new QPushButton(QString::fromUtf8(ButtonNames.data[i]->content), TopBar);
        Btn->setProperty("class", "item-top-bar");
        Btn->setMaximumWidth(120);
        TopBarItemsLayout->addWidget(Btn);

        QObject::connect(Btn, &QPushButton::clicked, [i, window, &OpenedMenu](){
            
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
                AddCString(&FileMenuButtons, (char*)"Create New Directory");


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
                        QPushButton *Btn = new QPushButton(QString::fromUtf8(FileMenuButtons.data[i]->content), FileMenu);
                        Btn->setFixedHeight(55);
                        Btn->setProperty("class", QString::fromUtf8(BtnClass.content));

                        QObject::connect(Btn, &QPushButton::clicked, [i, window](){
                            if (i == 0){
                                // Create text file
                                CodeLandWindow* window2 = new CodeLandWindow();
                                window2->setFixedSize(450, 350);
                                window2->setWindowTitle("Choose File Name...");
                                
                                QVBoxLayout *TempLayout = new QVBoxLayout(window2);

                                TempLayout->setAlignment(Qt::AlignCenter);

                                QLineEdit *FileName = new QLineEdit(window2);
                                FileName->setPlaceholderText("Enter file name...");
                            
                                QPushButton *SubmitButton = new QPushButton("Create", window2);

                                QLabel *warning = new QLabel("This file already exists", window2);
                                warning->setProperty("class", "lbl-warning");
                                warning->hide();

                                QObject::connect(SubmitButton, &QPushButton::clicked, [FileName, warning, window, window2](){
                                    QByteArray Local8Bit = FileName->text().toLocal8Bit();
                                    String path = CreateString((char*)"./");
                                    if (!CheckString(path)) {
                                        printf("Could not allocate memory\n");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!AppendCharArrayToString(&path, (char*)Local8Bit.data())){
                                        printf("Could not allocate memory");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!AppendCharArrayToString(&path, (char*)".txt")){
                                        printf("Could not allocate memory");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!Exists(path.content)){
                                        // make the file
                                        warning->hide();

                                        FILE *fptr;
                                        fptr = fopen(path.content, "w"); // create file

                                        QString str = FileName->text() + ".txt";

                                        QWidget *target = window->findChild<QWidget*>("fileListContent");
                                        if (target){
                                            QVBoxLayout *targetLayout = target->findChild<QVBoxLayout*>("fileListContentLayout");
                                            if (targetLayout){
                                                QPushButton *NewBtn = new QPushButton(str, target);
                                                NewBtn->setProperty("class", "file");
                                                NewBtn->setFixedHeight(30);
                                                targetLayout->addWidget(NewBtn);
                                            }

                                        }

                                        fclose(fptr);

                                        delete window2;
                                    } else {
                                        warning->show();
                                    }

                                    FreeString(&path);
                                });

                                TempLayout->addWidget(FileName);
                                TempLayout->addWidget(SubmitButton);
                                TempLayout->addWidget(warning);

                                window2->show();
                            } else if (i == 1) {
                                // Create file
                                CodeLandWindow* window2 = new CodeLandWindow();
                                window2->setFixedSize(450, 350);
                                window2->setWindowTitle("Choose File Name...");
                                
                                QVBoxLayout *TempLayout = new QVBoxLayout(window2);

                                TempLayout->setAlignment(Qt::AlignCenter);

                                QLineEdit *FileName = new QLineEdit(window2);
                                FileName->setPlaceholderText("Enter file name...");
                            
                                QPushButton *SubmitButton = new QPushButton("Create", window2);

                                QLabel *warning = new QLabel("This file already exists", window2);
                                warning->setProperty("class", "lbl-warning");
                                warning->hide();

                                QObject::connect(SubmitButton, &QPushButton::clicked, [FileName, warning, window, window2](){
                                    QByteArray Local8Bit = FileName->text().toLocal8Bit();
                                    String path = CreateString((char*)"./");
                                    if (!CheckString(path)) {
                                        printf("Could not allocate memory\n");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!AppendCharArrayToString(&path, (char*)Local8Bit.data())){
                                        printf("Could not allocate memory");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!Exists(path.content)){
                                        // make the file
                                        warning->hide();

                                        FILE *fptr;
                                        fptr = fopen(path.content, "w"); // create file

                                        QString str = FileName->text();

                                        QWidget *target = window->findChild<QWidget*>("fileListContent");
                                        if (target){
                                            QVBoxLayout *targetLayout = target->findChild<QVBoxLayout*>("fileListContentLayout");
                                            if (targetLayout){
                                                QPushButton *NewBtn = new QPushButton(str, target);
                                                NewBtn->setProperty("class", "file");
                                                NewBtn->setFixedHeight(30);
                                                targetLayout->addWidget(NewBtn);
                                            }

                                        }

                                        fclose(fptr);

                                        delete window2;
                                    } else {
                                        warning->show();
                                    }

                                    FreeString(&path);
                                });

                                TempLayout->addWidget(FileName);
                                TempLayout->addWidget(SubmitButton);
                                TempLayout->addWidget(warning);

                                window2->show();
                            } if (i == 2) {
                                CodeLandWindow* window2 = new CodeLandWindow();
                                window2->setFixedSize(450, 350);
                                window2->setWindowTitle("Choose Directory Name...");
                                
                                QVBoxLayout *TempLayout = new QVBoxLayout(window2);

                                TempLayout->setAlignment(Qt::AlignCenter);

                                QLineEdit *FileName = new QLineEdit(window2);
                                FileName->setPlaceholderText("Enter Directory name...");
                            
                                QPushButton *SubmitButton = new QPushButton("Create", window2);

                                QLabel *warning = new QLabel("This directory already exists", window2);
                                warning->setProperty("class", "lbl-warning");
                                warning->hide();

                                QObject::connect(SubmitButton, &QPushButton::clicked, [FileName, warning, window, window2](){
                                    QByteArray Local8Bit = FileName->text().toLocal8Bit();
                                    String path = CreateString((char*)"./");
                                    if (!CheckString(path)) {
                                        printf("Could not allocate memory\n");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!AppendCharArrayToString(&path, (char*)Local8Bit.data())){
                                        printf("Could not allocate memory");
                                        exit(EXIT_FAILURE);
                                    }

                                    if (!Exists(path.content)){
                                        // make the file
                                        warning->hide();

                                        if (!CreateDirectory(path.content)){
                                            warning->setText("Could not create directory");
                                            warning->show();
                                        } else {

                                            QString str = FileName->text();

                                            QWidget *target = window->findChild<QWidget*>("fileListContent");
                                            if (target){
                                                QVBoxLayout *targetLayout = target->findChild<QVBoxLayout*>("fileListContentLayout");
                                                if (targetLayout){
                                                    QPushButton *NewBtn = new QPushButton(str, target);
                                                    NewBtn->setProperty("class", "file");
                                                    NewBtn->setFixedHeight(30);
                                                    targetLayout->addWidget(NewBtn);
                                                }

                                            }
                                        }

                                        delete window2;
                                    } else {
                                        warning->setText("This directory already exists");
                                        warning->show();
                                    }

                                    FreeString(&path);
                                });

                                TempLayout->addWidget(FileName);
                                TempLayout->addWidget(SubmitButton);
                                TempLayout->addWidget(warning);

                                window2->show();
                            }
                        });

                        FileMenuContentLayout->addWidget(Btn);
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

    QScrollArea *FilesScroll = new QScrollArea(Files);
    FilesScroll->setWidgetResizable(1);
    FilesScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QWidget *FilesContent = new QWidget();
    FilesContent->setObjectName("fileListContent");
    QVBoxLayout *FileContentLayout = new QVBoxLayout(FilesContent);
    FileContentLayout->setObjectName("fileListContentLayout");
    FileContentLayout->setSizeConstraint(QLayout::SetMinAndMaxSize);


    MainEditorLayout->addWidget(Files, 1);

    StringList lst = ListFiles((char*)"./");

    size_t i = 0;
    int isDir = 0;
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

        isDir = IsDirectory(FullPath.content);

        FreeString(&FullPath);

        QPushButton *CurrentFile = new QPushButton(QString::fromUtf8(lst.data[i]->content), FilesContent);
        CurrentFile->setFixedHeight(30);
        CurrentFile->setProperty("class", "file");

        QObject::connect(CurrentFile, &QPushButton::clicked, [CurrentFile, isDir](){
            if (!isDir){
                QByteArray pathArray = CurrentFile->text().toUtf8();
                char* path = pathArray.data();
                File ToCat = ReadFile(path);
                if (!CheckFile(ToCat)) {
                    printf("Could not open the file\n");
                    exit(EXIT_FAILURE);
                } else {

                    printf("%s\n", ToCat.content.content);

                    FreeFile(&ToCat);
                }
            } else {
                // StringList DirectoryContent = ListFiles("");
            }
        });

        FileContentLayout->addWidget(CurrentFile);
        FreeString(&FullPath);
        i++;
    }


    FilesScroll->setWidget(FilesContent);
    FileLayout->addWidget(FilesScroll);

    FreeStringList(&lst);

    QWidget *Renderer = new QWidget(MainEditor);
    QVBoxLayout *RendererLayout = new QVBoxLayout(Renderer);
    Editor *TextEditor = new Editor(Renderer);

    RendererLayout->addWidget(TextEditor);
    MainEditorLayout->addWidget(Renderer, 3);


    Layout->addWidget(TopBar);
    Layout->addWidget(MainEditor);
    
    // showing window
    window->show();

    return app.exec();
}
