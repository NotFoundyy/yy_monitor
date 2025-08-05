#ifndef ENCODETOH264_H
#define ENCODETOH264_H

#include <QString>
#include <QDebug>
#include <QImage>
#include "model/mainmodel.h"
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

class EncodeToH264
{
public:
    EncodeToH264();
    void prepareEncoder();
    void encodeFrame(AVFrame * yuvFrame);
    void writeTailer();
    void setWH(int w, int h);
private:
    AVOutputFormat *outFormat;
    AVFormatContext *pFormatContext;
    AVCodecContext *pCodecContext;
    AVStream *newStream;
    AVCodec *encoder;
    AVPacket *pkt;
    int pkt_index;
    int width, height;
};

#endif // ENCODETOH264_H
