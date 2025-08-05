#ifndef PLAYTHREAD_H
#define PLAYTHREAD_H
#include <QThread>
#include <QString>
#include <QDebug>
#include <QImage>
extern "C"
{
    #include "libavcodec/avcodec.h"
    #include "libavdevice/avdevice.h"
    #include "libavfilter/avfilter.h"
    #include "libavformat/avformat.h"
    #include "libavutil/avutil.h"
    #include "libswresample/swresample.h"
    #include "libswscale/swscale.h"
};
class PlayThread:public QThread
{
    Q_OBJECT
public:
    PlayThread(QString video_path);
    int openVideo();
    int findVideoStream();
    int openDecode();
    void prepareData();
    volatile int speed;
    volatile bool playStatus;
protected:
    void run();
private:
    AVFormatContext * pFormatContext;
    AVCodecContext * pCodeContext;
    AVCodec *decoder;
    int videoIndex;
    AVPacket *pkt;
    AVFrame *picture;
    AVFrame *rgbPicture;
    SwsContext *pSWscontext;
    QImage img;
    uint8_t *buffer;
    QString video_path;

signals:
    void sendImg(QImage);
};

#endif // PLAYTHREAD_H
