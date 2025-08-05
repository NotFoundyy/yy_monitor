#include "encodetoh264.h"
#include <QDateTime>
#include <QDir>
EncodeToH264::EncodeToH264()
{
    av_register_all();
    this->pkt = av_packet_alloc();
    this->pkt_index = 0;
}

void EncodeToH264::prepareEncoder()
{
    this->pFormatContext = avformat_alloc_context();

    // 获取保存路径
    QString path = MainModel::getInstance()->getVideoPath();

    // 构造完整的文件路径
    QString video_name = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".h264";
    QString fullPath = path + "/" + video_name;  // 在路径后加上文件名

    this->outFormat = av_guess_format(nullptr, fullPath.toUtf8(), nullptr);
    if (nullptr == this->outFormat) {
        qDebug() << "av_guess_format fail";
        return;
    }
    this->pFormatContext->oformat = this->outFormat;

    // 打开文件进行写入
    int res = avio_open(&this->pFormatContext->pb, fullPath.toUtf8(), AVIO_FLAG_WRITE);
    if (res < 0) {
        qDebug() << "avio_open fail, unable to open file:" << fullPath;
        return;
    }

    this->newStream = avformat_new_stream(this->pFormatContext, nullptr);
    if (nullptr == this->newStream) {
        qDebug() << "avformat_new_stream fail";
        return;
    }

    this->pCodecContext = this->newStream->codec;
    this->pCodecContext->width = this->width;
    this->pCodecContext->height = this->height;
    this->pCodecContext->time_base = {1, 25};
    this->pCodecContext->bit_rate = 400000;
    this->pCodecContext->framerate = {25, 1};
    this->pCodecContext->gop_size = 10;

    this->pCodecContext->qmax = 51;
    this->pCodecContext->qmin = 10;
    this->pCodecContext->max_b_frames = 0;
    this->pCodecContext->codec_id = this->outFormat->video_codec;
    this->pCodecContext->codec_type = AVMEDIA_TYPE_VIDEO;
    this->pCodecContext->pix_fmt = AV_PIX_FMT_YUV420P;

    this->encoder = avcodec_find_encoder(this->pCodecContext->codec_id);
    if (nullptr == this->encoder) {
        qDebug() << "find_encoder fail";
        return;
    }

    res = avcodec_open2(this->pCodecContext, this->encoder, nullptr);
    if (res < 0) {
        //qDebug() << "avcodec_open2 fail";
        return;
    }

    res = avformat_write_header(this->pFormatContext, nullptr);
    if (res < 0) {
        qDebug() << "avformat_write_header fail";
        return;
    }
}


void EncodeToH264::encodeFrame(AVFrame *yuvFrame)
{
    int res = avcodec_send_frame(this->pCodecContext, yuvFrame);
    if(res < 0){
        qDebug() << "avcodec_send_frame fail";
        return;
    }

    while(res >= 0){
        yuvFrame->pts = this->pkt_index++;
        res = avcodec_receive_packet(this->pCodecContext, this->pkt);
        if(res == AVERROR(EAGAIN) || res == AVERROR_EOF){
            //qDebug() << "create pkt sucess no more pkt";
            break;
        }
        res = av_interleaved_write_frame(this->pFormatContext, this->pkt);
        if(res == 0){
        }
    }
    av_packet_unref(this->pkt);
}

void EncodeToH264::writeTailer()
{
    av_write_trailer(this->pFormatContext);

    avio_close(this->pFormatContext->pb);

    avformat_free_context(this->pFormatContext);
}

void EncodeToH264::setWH(int w, int h)
{
    this->width = w;
    this->height = h;
}
