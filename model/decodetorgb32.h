#ifndef DECODETORGB32_H
#define DECODETORGB32_H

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

class DecodeToRGB32
{
public:
    DecodeToRGB32();
    int openVideo(QString video_path);
    int findVideoStream();
    int openDecode();
    void prepareData();
    void decodeRGB();
private:
    AVFormatContext * pFormatContext;
    AVCodecContext * pCodeContext;
    AVCodec *decoder;
    int videoIndex;
    AVPacket *pkt;
    AVFrame *picture;
    AVFrame *rgbPicture;
    AVFrame *yuvPicture;
    SwsContext *pSWscontext, *yuvpSWscontext;
    QImage img;
    uint8_t *buffer, *yuvbuffer;
};

#endif // DECODETORGB32_H
