#include "decodetoh264.h"
#include <QDebug>
#include <stdio.h>
DecodeToH264::DecodeToH264()
{
    int video_index = -1;
    av_register_all();
    AVFormatContext * pFormatContext = avformat_alloc_context();
    int res = avformat_open_input(&pFormatContext, "../filein/1.avi", nullptr, nullptr);
    if(res == 0){
        qDebug() << "success";
    }else{
        qDebug() << "error";
        return;
    }
    avformat_find_stream_info(pFormatContext,nullptr);
    if(res >= 0){
        qDebug() << "find success";
    }else{
        qDebug() << "find error";
        return;
    }
    for (int i = 0;i < pFormatContext->nb_streams;i++) {
        if(pFormatContext->streams[i]->codec->codec_type == AVMEDIA_TYPE_VIDEO){
            video_index = i;
            break;
        }
    }
    if(video_index == -1){
        qDebug() << "find_stream error";
        return;
    }
    qDebug() << "find_stream success";

    AVCodecContext *pCodecContext = pFormatContext->streams[video_index]->codec;
    AVCodec *decoder = avcodec_find_decoder(pCodecContext->codec_id);
    if(decoder == nullptr){
        qDebug() << "find_decoder error";
        return;
    }
    qDebug() << "find_decoder success";
    res = avcodec_open2(pCodecContext, decoder, nullptr);
    if(res != 0){
        qDebug() << "open_decoder error";
        return;
    }
    qDebug() << "open_decoder success";

    FILE * fp = fopen("save.h264", "wb+");
    AVPacket *pkt = (AVPacket *)malloc(sizeof (AVPacket));
    while (av_read_frame(pFormatContext, pkt) == 0){
        if(video_index == pkt->stream_index){
            fwrite(pkt->data, pkt->size,1,fp);
        }
        av_packet_unref(pkt);
    }
    avformat_close_input(&pFormatContext);
    fclose(fp);
}
