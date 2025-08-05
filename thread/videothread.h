#ifndef VIDEOTHREAD_H
#define VIDEOTHREAD_H
#include <QThread>
#include <QString>
#include <QDebug>
#include <QImage>
#include "model/encodetoh264.h"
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
class VideoThread:public QThread
{
    Q_OBJECT
public:
    VideoThread(QString video_path);
    int openVideo();
    int findVideoStream();
    int openDecode();
    void prepareData();
    QImage getCurrentFrame();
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
    AVFrame *rgbPicture, *yuvPicture;
    SwsContext *pSWscontext, *yuvpSWscontext;
    QImage img;
    uint8_t *buffer, *yuvbuffer;
    QString video_path;
    EncodeToH264 *toH264;
signals:
    void sendImg(QImage);
    void progressChanged(int value);  // 用来发送进度值的信号
};


#endif // VIDEOTHREAD_H
