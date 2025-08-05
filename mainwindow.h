#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QBoxLayout>
#include <QAudioOutput>
#include <QWheelEvent>
#include <QKeyEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QLabel *label;
    QSlider *slider;
    int currentIndex = 0;
    QMediaPlayer *player;
    QVideoWidget *videoWidget;
    QPushButton *btnImport;
    QPushButton *btnAction;
    QPushButton *btnSkipForward, *btnSkipBackward, *btnNextVideo, *btnBackVideo, *  btnStopVideo;
    QAudioOutput *audioOutput;
    QVector<QString> files;
    bool isMuted;
    qreal previousVolume = 1.0;
    QPushButton *btnMute;
    QPushButton *btnMaximize;
    QPushButton *btnPlayList;
    bool IsMaximized;


    void setStyleCSS();
    void VolumeIcons();
private slots:
    void OnImport();
    void OnSkipForward();
    void OnSkipBackward();
    void OnResumePause();
    void OnStopVideo();
    void OnNextVideo();
    void OnBackVideo();
    void OnVolumeUp();
    void OnVolumeDown();
    void OnPlay();
    void setTittle();
    void Mute();
    void MaximizeScreen();

protected:
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
};
#endif // MAINWINDOW_H
