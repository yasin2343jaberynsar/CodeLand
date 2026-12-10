// C includes
#include <stdio.h>
#include <stdlib.h>
extern "C" {
    #include <strings/cdstring.h>
    #include <files/files.h>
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

// CPP standard library includes
#include <vector>

#define URL "https://github.com/yasin2343jaberynsar/CodeLand"

class Button {
    public:
    QPushButton *btn;
    
    Button(QWidget *window, String text) {
        QString str = QString::fromUtf8(text.content);
        btn= new QPushButton(str, window);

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

// MENUS

int OpenFileMenu(){
    return 0;
}

int main(int argc, char **argv){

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
    QWidget window;
    

    // app Layout
    QVBoxLayout Layout (&window);
    QWidget TopBar;
    TopBar.setObjectName("top-bar");
    TopBar.setMaximumHeight(50);
    QHBoxLayout TopBarLayout (&TopBar);

    Layout.setContentsMargins(0, 0, 0, 0);
    
    TopBarLayout.setSpacing(10);


    std::vector<char*> ButtonNames = { (char*)"File", (char*)"Edit", (char*)"Selection", (char*)"Terminal", (char*)"Help" };

    // buttons
    String ButtonClassStr = CreateString((char*)"item-top-bar");
    if (!CheckString(ButtonClassStr)){
        printf("\033[31mCould not allocate memory\033[0m\n");
        exit(EXIT_FAILURE);
    }

    QPushButton Logo ("", &TopBar);
    Logo.setProperty("class", "item-top-bar");
    QIcon icon ("assets/icon.png");
    Logo.setIcon(icon);
    Logo.setIconSize(QSize(32, 32));

    Logo.setMaximumWidth(120);

    TopBarLayout.addWidget(&Logo);

    QObject::connect(&Logo, &QPushButton::clicked, [](){
        QDesktopServices::openUrl(QUrl(URL));
    });

    
    for (int i=0; i<ButtonNames.size(); i++){
        String BtnText = CreateString(ButtonNames[i]);
        if (!CheckString(BtnText)){
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }
        Button Btn (&TopBar, BtnText);
        Btn.SetClass(ButtonClassStr);
        Btn.SetName(BtnText);
        Btn.btn->setMaximumWidth(120);
        TopBarLayout.addWidget(Btn.btn);

        QObject::connect(Btn.btn, &QPushButton::clicked, [&i](){
            if (i == 0){
                OpenFileMenu();
            }
        });

        FreeString(&BtnText);
    }
    FreeString(&ButtonClassStr);



    Layout.addWidget(&TopBar);


    
    // showing window
    window.show();

    return app.exec();
}
