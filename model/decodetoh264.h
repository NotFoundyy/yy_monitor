#ifndef DECODETOH264_H
#define DECODETOH264_H
extern "C"
{
    #include "libavcodec/avcodec.h"
    #include "libavdevice/avdevice.h"
    #include "libavfilter/avfilter.h"
    #include "libavformat/avformat.h"
    #include "libavutil/avutil.h"
    #include "libswresample/swresample.h"
    #include "libswscale/swscale.h"
}

class DecodeToH264
{
public:
    DecodeToH264();
};

#endif // DECODETOH264_H
