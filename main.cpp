#include <stdio.h>
#include <stdlib.h>
extern "C" {
    #include <strings/cdstring.h>
}

// QT Includes
#include <QApplication>
#include <QPushButton>
#include <QString>
#include <QFile>
#include <QHBoxLayout>
#include <QVBoxLayout>

class Button {
    private:
    QPushButton btn;
    public:
    Button(QWidget *window, String text) {
        if (window != NULL){
            btn.setParent(window);
        }
        QString str = QString::fromUtf8(text.content);
        btn.setText(str);
    };
    void Text(String text){
        QString str = QString::fromUtf8(text.content);
        btn.setText(str);
    };
    void SetName(String text){
        QString str = QString::fromUtf8(text.content);
        btn.setObjectName(str);
    };
    void SetClass(String text){
        QString ClassName = QString::fromUtf8(text.content);
        btn.setProperty("class", ClassName);
    }
};

int main(int argc, char **argv){

    // creating the QApplication instance
    QApplication app (argc, argv);

    // loading the styles
    QFile styles ("styles/main.qss");

    if (styles.open(QFile::ReadOnly | QFile::Text)){
        app.setStyleSheet(styles.readAll());
        styles.close();
    } else {
        printf("\033[31mCould not load styles\033[0m\n");
        
        exit(EXIT_FAILURE);
    }

    // creating window
    QWidget window;
    

    // app Layout
    QVBoxLayout Layout (&window);

    QHBoxLayout TopBarLayout;
    
    QWidget TopBar;
    TopBar.setObjectName("top-bar");
    TopBar.setMaximumHeight(50);

    // buttons
    char TxtFile[] = "File";
    String TextFile = CreateString(TxtFile);
    Button FileButton (&TopBar, TextFile);
    char FileButtonClass[] = "item-top-bar";
    String FileButtonClassStr = CreateString(FileButtonClass);
    FileButton.SetClass(FileButtonClassStr);

    Layout.addLayout(&TopBarLayout);
    TopBarLayout.addWidget(&TopBar);


    
    // showing window
    window.show();

    return app.exec();
}
