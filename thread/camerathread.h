#ifndef CAMERATHREAD_H
#define CAMERATHREAD_H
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

class cameraThread:public QThread
{
    Q_OBJECT
public:
    cameraThread(QString video_path);
    int openVideo();
    int findVideoStream();
    int openDecode();
    void prepareData();
    QImage getCurrentFrame();  // 获取当前帧的方法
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
    QString camera;
    QString video_path;
    EncodeToH264 *toH264;
signals:
    void sendImg(QImage);
};

#endif // CAMERATHREAD_H
