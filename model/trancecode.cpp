#include "trancecode.h"

TranceCode::TranceCode(QString sourcePath, QString destPath)
{
    this->sourcePath = sourcePath;
    this->destPath = destPath;
    this->video_index = -1;
    this->pkt = (AVPacket *)malloc(sizeof(AVPacket));
    av_register_all();
}

void TranceCode::initDecode()
{
    this->pFormatContext = avformat_alloc_context();
    int res = avformat_open_input(&this->pFormatContext, this->sourcePath.toUtf8(), nullptr, nullptr);
    if(res != 0){
        qDebug() << "open_input fail";
        return;
    }
//    qDebug() << "open_input sucess";

    res = avformat_find_stream_info(this->pFormatContext, nullptr);
    if(res < 0){
        qDebug() << "find_stream_info fail";
        return;
    }
//    qDebug() << "find_stream_info sucess";
    for(int i = 0;i < this->pFormatContext->nb_streams;i++){
        if(AVMEDIA_TYPE_VIDEO == this->pFormatContext->streams[i]->codec->codec_type){
            this->video_index = i;
            break;
        }
    }
    if(this->video_index == -1){
        qDebug() << "find_stream_stream_info fail";
        return;
    }
//    qDebug() << "find_stream_stream_info sucess";
}

void TranceCode::initEncode()
{
    this->destpFormatContext = avformat_alloc_context();

    this->oformat = av_guess_format(nullptr, this->destPath.toUtf8(), nullptr);
    if(nullptr == this->oformat){
        qDebug() << "guess_format fail";
        return;
    }
    this->destpFormatContext->oformat = this->oformat;
//    qDebug() << "guess_format sucess";

    int res = avio_open(&this->destpFormatContext->pb, this->destPath.toUtf8(), AVIO_FLAG_WRITE);
    if(res < 0){
        qDebug() << "avio_open fail";
        return;
    }
//    qDebug() << "avio_open sucess";

    this->newStream = avformat_new_stream(this->destpFormatContext, nullptr);
    if(nullptr == newStream){
        qDebug() << "newStream fail";
        return;
    }
//    qDebug() << "newStream sucess";

    res = avcodec_parameters_copy(newStream->codecpar, this->pFormatContext->streams[this->video_index]->codecpar);
    newStream->codecpar->codec_tag = 0;
    newStream->codecpar->codec_type = AVMEDIA_TYPE_VIDEO;
    if(res < 0){
        qDebug() << "avcodec_parameters_copy fail";
        return;
    }
//    qDebug() << "avcodec_parameters_copy sucess";

    res = avformat_write_header(this->destpFormatContext, nullptr);
    if(res < 0){
        qDebug() << "avformat_write_header fail";
        return;
    }
//    qDebug() << "avformat_write_header sucess";
}

void TranceCode::trance()
{
    int res = 0;
    int framecount = 0;
    while(av_read_frame(this->pFormatContext, this->pkt) == 0){
        if(this->pkt->stream_index == this->video_index){
            framecount++;
            //qDebug() << "num:" << framecount;
            if(this->pkt->pts == AV_NOPTS_VALUE){
                AVRational time_base1 = this->pFormatContext->streams[this->video_index]->time_base;
                int64_t duration = (double)AV_TIME_BASE / av_q2d(this->pFormatContext->streams[this->video_index]->r_frame_rate);
                this->pkt->pts = (double)(framecount * duration) / (double)(av_q2d(time_base1) * AV_TIME_BASE);
                this->pkt->dts = this->pkt->pts;
                this->pkt->duration = duration / (double)(av_q2d(time_base1) * AV_TIME_BASE);
            }else if(this->pkt->pts < this->pkt->dts){
                continue;
            }
            this->pkt->pts = av_rescale_q_rnd(this->pkt->pts, this->pFormatContext->streams[this->video_index]->time_base,
                                this->newStream->time_base, (AVRounding)(AV_ROUND_INF | AV_ROUND_PASS_MINMAX));
            this->pkt->dts = av_rescale_q_rnd(this->pkt->dts, this->pFormatContext->streams[this->video_index]->time_base,
                                this->newStream->time_base, (AVRounding)(AV_ROUND_INF | AV_ROUND_PASS_MINMAX));
            this->pkt->duration = av_rescale_q(this->pkt->duration, this->pFormatContext->streams[this->video_index]->time_base, this->newStream->time_base);
            this->pkt->pos = -1;
            this->pkt->flags |= AV_PKT_FLAG_KEY;
            this->pkt->stream_index = 0;

            res = av_interleaved_write_frame(this->destpFormatContext, this->pkt);
            if(res == 0){
                //qDebug() << "write_frame sucess" << framecount;
            }
        }
        av_packet_unref(this->pkt);
    }
    av_write_trailer(this->destpFormatContext);
    avcodec_close(this->destpFormatContext->streams[this->video_index]->codec);
    avformat_close_input(&this->pFormatContext);
    av_free(this->pFormatContext);
    av_free(this->destpFormatContext);
}
