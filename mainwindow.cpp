#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPushButton>
#include <QFileDialog>
#include <QStyle>
#include <QLabel>
#include <QWheelEvent>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    player = new QMediaPlayer(this);
    videoWidget = new QVideoWidget(this);
    audioOutput = new QAudioOutput(this);
    player->setVideoOutput(videoWidget);
    player->setAudioOutput(audioOutput);
    IsMaximized = false;

    // Initializing buttons
    btnImport = new QPushButton(this);
    btnAction = new QPushButton(this);
    btnSkipForward = new QPushButton(this);
    btnSkipBackward = new QPushButton(this);
    btnNextVideo = new QPushButton(this);
    btnBackVideo = new QPushButton(this);
    btnStopVideo = new QPushButton(this);
    label = new QLabel(this);
    btnMute = new QPushButton(this);
    btnMaximize = new QPushButton(this);

    //Resize Buttons and Focus
    QList<QPushButton*> buttons = {
        btnImport, btnAction, btnSkipForward, btnSkipBackward,
        btnNextVideo, btnBackVideo, btnStopVideo, btnMute, btnMaximize
    };

    for (auto btn : buttons) {
        btn->setFixedSize(64, 64);
        btn->setFocusPolicy(Qt::NoFocus);
        btn->setIconSize(QSize(32,32));
    }


    //SetIcons
    btnImport->setIcon(QIcon("Icons/import.svg"));
    btnAction->setIcon(QIcon("Icons/play.svg"));
    btnBackVideo->setIcon(QIcon("Icons/back.svg"));
    btnNextVideo->setIcon(QIcon("Icons/next.svg"));
    btnMaximize->setIcon(QIcon("Icons/fullscreen.svg"));
    btnSkipForward->setIcon(QIcon("Icons/seek-forward.svg"));
    btnSkipBackward->setIcon(QIcon("Icons/seek-backward.svg"));
    btnStopVideo->setIcon(QIcon("Icons/stop.svg"));
    btnMute->setIcon(QIcon("Icons/volume-muted.svg"));


    audioOutput->setVolume(100);

    QVBoxLayout *layout = new QVBoxLayout();
    QHBoxLayout *controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(btnImport);
    controlsLayout->addWidget(btnAction);
    controlsLayout->addWidget(btnSkipBackward);
    controlsLayout->addWidget(btnSkipForward);
    controlsLayout->addWidget(btnBackVideo);
    controlsLayout->addWidget(btnNextVideo);
    controlsLayout->addWidget(btnStopVideo);
    controlsLayout->addWidget(btnMute);
    controlsLayout->addWidget(btnMaximize);

    layout->addWidget(videoWidget);
    layout->addLayout(controlsLayout);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(layout);

    // ESSENCIAL:
    setCentralWidget(centralWidget);

    // Conectando os botões
    connect(btnImport, &QPushButton::clicked, this, &MainWindow::OnImport);
    connect(btnAction, &QPushButton::clicked, this, &MainWindow::OnResumePause);
    connect(btnSkipForward, &QPushButton::clicked, this, &MainWindow::OnSkipForward);
    connect(btnSkipBackward, &QPushButton::clicked, this, &MainWindow::OnSkipBackward);
    connect(btnNextVideo, &QPushButton::clicked, this, &MainWindow::OnNextVideo);
    connect(btnBackVideo, &QPushButton::clicked, this, &MainWindow::OnBackVideo);
    connect(btnStopVideo, &QPushButton::clicked, this, &MainWindow::OnStopVideo);
    connect(btnMute, &QPushButton::clicked, this, &MainWindow::Mute);
    connect(btnMaximize, &QPushButton::clicked, this, &MainWindow::MaximizeScreen);


    //Simple function calls
    setStyleCSS();

}

MainWindow::~MainWindow()
{


}

void MainWindow::MaximizeScreen()
{
    if(IsMaximized == false)
    {
        showFullScreen();
        IsMaximized = true;
        btnMaximize->setIcon(QIcon("Icons/fullscreen-exit.svg"));
    }
    else
    {
        showMaximized();
        IsMaximized = false;
        btnMaximize->setIcon(QIcon("Icons/fullscreen.svg"));
    }
}
void MainWindow::OnImport()
{
    QStringList fileDialog = QFileDialog::getOpenFileNames(this, "Open Video", "", "Videos (*.mp4 *.avi *.mkv)");
    if(fileDialog.empty())
    {
        qDebug()<<"Nenhum Selecionado";
        return;
    }
    files.clear();
    for (auto &x : fileDialog)
    {
        files.append(x);
    }
    OnPlay();
}

void MainWindow::OnSkipForward()
{
    int newPos = player->position() + 10000;
    if(newPos > player->duration())
    {
        newPos = player->position();
    }
    player->setPosition(newPos);
}

void MainWindow::OnSkipBackward()
{
    qint64 newPosition = player->position() - 10000;  // Voltar 10 segundos (10000ms)

    if (newPosition < 0)  // Se for menor que zero, trava no início
    {
        newPosition = 0;
    }

    player->setPosition(newPosition);
    qDebug() << "Kill";

}

void MainWindow::OnResumePause()
{
    if(player->playbackState() == QMediaPlayer::PlayingState)
    {
        player->pause();
        btnAction->setIcon(QIcon("Icons/pause.svg"));
    }
    else
    {
        player->play();
        btnAction->setIcon(QIcon("Icons/play.svg"));
    }
}

void MainWindow::OnStopVideo()
{
    player->stop();
}

void MainWindow::OnNextVideo()
{
    if(currentIndex < files.size() - 1)
    {
        currentIndex++;
        OnPlay();
    }
    else
    {
        currentIndex = 0;
        OnPlay();
    }
}
void MainWindow::OnBackVideo ()
{
    if(currentIndex > 0)
    {
        currentIndex--;
        OnPlay();
    }
    else
    {
        currentIndex=files.size() - 1;
        OnPlay();
    }
}
void MainWindow::OnVolumeUp()
{
    qreal volume = audioOutput->volume();
    volume += 0.1;
    if(volume > 1.0) volume = 1.0;
    audioOutput->setVolume(volume);
}

void MainWindow::OnVolumeDown()
{
    qreal volume = audioOutput->volume();
    volume -= 0.1;
    if(volume < 0.0) volume = 0.0;
    audioOutput->setVolume(volume);
}

void MainWindow::OnPlay()
{
    player->setSource(files[currentIndex]);
    player->play();
    btnAction->setIcon(QIcon("Icons/play.svg"));
}

void MainWindow::setTittle()
{
    label->setText(files[currentIndex]);

}

void MainWindow::Mute()
{
    if(isMuted)
    {
        // Desmutar: restaurar volume antigo
        audioOutput->setVolume(previousVolume);
        isMuted = false;
        VolumeIcons();
    }
    else
    {
        // Mutar: salvar volume e colocar volume zero
        previousVolume = audioOutput->volume();
        audioOutput->setVolume(0.0);
        isMuted = true;
        VolumeIcons();
    }
}


void MainWindow::wheelEvent(QWheelEvent *event)
{
    if (event->angleDelta().y() > 0)
    {
        isMuted = false;
        OnVolumeUp();
        VolumeIcons();

    }
    else if (event->angleDelta().y() < 0)
    {
        isMuted = false;
        OnVolumeDown();
        VolumeIcons();
    }


}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    switch(event->key())
    {
        case Qt::Key_Up:
        case Qt::Key_Plus:
        case Qt::Key_VolumeUp:
        {
            OnVolumeUp();
            break;
        }
        case Qt::Key_Down:
        case Qt::Key_Minus:
        case Qt::Key_VolumeDown:
        {
            OnVolumeDown();
            break;
        }
        case Qt::Key_Space:
        {
            OnResumePause();
            break;
        }
        case Qt::Key_Right:
        {
            OnSkipForward();
            break;
        }
        case Qt::Key_Left:
        {
            OnSkipBackward();
            break;
        }
        case Qt::Key_M:
        case Qt::Key_VolumeMute:
        {
            Mute();
            break;
        }
    }
}

void MainWindow::setStyleCSS()
{
    qApp->setStyleSheet(R"(
        QPushButton {
            width: 32px;
            height: 32px;
            border-radius: 6px;
            background-color: #2e3440;     /* tom escuro agradável */
            color: white;
            border: 1.5px solid #4c566a;   /* borda discreta */
            padding: 0px;
            margin: 2px;
        }
        QPushButton:hover {
            background-color: #434c5e;     /* tom mais claro no hover */
            border: 1.5px solid #81a1c1;   /* borda azul suave no hover */
        }
        QPushButton:pressed {
            background-color: #3b4252;     /* tom mais escuro ao clicar */
            border: 1.5px solid #5e81ac;
        }
        QPushButton:disabled {
            background-color: #4c566a;
            color: #d8dee9aa;
            border: 1.5px solid #434c5e;
        }
        QPushButton:focus {
            outline: none;                 /* tira o contorno de foco padrão */
            box-shadow: 0 0 5px 2px #81a1c1;
        }
    )");
}

void MainWindow::VolumeIcons()
{
    qreal volume = audioOutput->volume();  // valor entre 0.0 e 1.0

    if (isMuted)
    {
        btnMute->setIcon(QIcon("Icons/volume-muted.svg"));
    }
    else if (volume == 0.0)
    {
        btnMute->setIcon(QIcon("Icons/volume-none.svg"));
    }
    else if (volume > 0.0 && volume <= 0.3)
    {
        btnMute->setIcon(QIcon("Icons/volume-low.svg"));
    }
    else
    {
        btnMute->setIcon(QIcon("Icons/volume-high.svg"));
    }

    btnMute->setIconSize(QSize(35, 35));
}
