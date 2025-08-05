#ifndef TRANCECODE_H
#define TRANCECODE_H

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
class TranceCode
{
public:
    TranceCode(QString sourcePath, QString destPath);
    void initDecode();
    void initEncode();
    void trance();
private:
    QString sourcePath;
    QString destPath;
    AVFormatContext *pFormatContext, *destpFormatContext;
    AVOutputFormat *oformat;
    int video_index;
    AVPacket *pkt;
    AVStream * newStream;
};

#endif // TRANCECODE_H
