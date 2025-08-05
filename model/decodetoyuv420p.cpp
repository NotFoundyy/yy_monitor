#include "decodetoyuv420p.h"

DecodeToYUV420P::DecodeToYUV420P()
{
    av_register_all();
    this->videoIndex = -1;
    this->toH264 = new EncodeToH264();
    this->toH264->prepareEncoder();
}
//打开视频
int DecodeToYUV420P::openVideo(QString video_path)
{
    this->pFormatContext = avformat_alloc_context();
    int res = avformat_open_input(&this->pFormatContext, video_path.toUtf8(), nullptr, nullptr);
    if(res != 0){
        qDebug() << "open_input fail";
        return -1;
    }
    return 0;
}

int DecodeToYUV420P::findVideoStream()
{
    int res = avformat_find_stream_info(this->pFormatContext, nullptr);
    if(res < 0){
        qDebug() << "find_stream_info fail";
        return -1;
    }
    for (int i = 0;i < this->pFormatContext->nb_streams;i++) {
        if(this->pFormatContext->streams[i]->codec->codec_type == AVMEDIA_TYPE_VIDEO){
            this->videoIndex = i;
            break;
        }
    }
    if(this->videoIndex == -1){
        qDebug() << "find_stream index fail";
        return -1;
    }
    return 0;
}

int DecodeToYUV420P::openDecode()
{
    this->pCodeContext = this->pFormatContext->streams[videoIndex]->codec;

    this->decoder = avcodec_find_decoder(this->pCodeContext->codec_id);
    if(nullptr == this->decoder){
        qDebug() << "find_decoder fail";
        return -1;
    }

    int res = avcodec_open2(this->pCodeContext, this->decoder, nullptr);
    if(res != 0){
        qDebug() << "avcodec_open2 fail";
        return -1;
    }
    return 0;
}

void DecodeToYUV420P::prepareData()
{
    this->pkt = (AVPacket *)malloc(sizeof (AVPacket));

    this->picture = av_frame_alloc();
    this->yuvPicture = av_frame_alloc();

    this->picture->width = this->pCodeContext->width;
    this->picture->height = this->pCodeContext->height;
    this->picture->format = this->pCodeContext->pix_fmt;

    this->yuvPicture->width = this->pCodeContext->width;
    this->yuvPicture->height = this->pCodeContext->height;
    this->yuvPicture->format = this->pCodeContext->pix_fmt;

    int numyuv = avpicture_get_size(AV_PIX_FMT_YUV420P, this->pCodeContext->width, this->pCodeContext->height);
    this->yuvbuffer = (uint8_t *)av_malloc(numyuv *sizeof (uint8_t));
    avpicture_fill((AVPicture *)yuvPicture, yuvbuffer, AV_PIX_FMT_YUV420P,
                   this->pCodeContext->width, this->pCodeContext->height);
    this->yuvpSWscontext = sws_getContext(this->pCodeContext->width, this->pCodeContext->height, this->pCodeContext->pix_fmt,
                                          this->pCodeContext->width, this->pCodeContext->height, AV_PIX_FMT_YUV420P,
                                          SWS_BICUBIC, nullptr, nullptr, nullptr);
}

void DecodeToYUV420P::decodeYUV420P()
{
//    char filename[20] = "saveYUV420P.yuv";
//    FILE *fp = fopen(filename, "wb+");
    int count = 0;
    int size = this->pCodeContext->width * this->pCodeContext->height;
    qDebug() << "width:" << this->pCodeContext->width << ";height:" << this->pCodeContext->height;
    while(av_read_frame(this->pFormatContext, this->pkt) == 0){
        if(this->pkt->stream_index == this->videoIndex){
            int got_picture_ptr = -1;
            avcodec_decode_video2(this->pCodeContext, this->picture, &got_picture_ptr, this->pkt);
            if(got_picture_ptr != 0){
                sws_scale(this->yuvpSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                          this->yuvPicture->data, this->yuvPicture->linesize);

                this->toH264->encodeFrame(this->yuvPicture);
                //生产yuv文件
//                fwrite(this->yuvPicture->data[0], size, 1, fp);
//                fwrite(this->yuvPicture->data[1], size/4, 1, fp);
//                fwrite(this->yuvPicture->data[2], size/4, 1, fp);
                ++count;
            }
        }
        av_packet_unref(this->pkt);
    }
//    fclose(fp);
    qDebug() << "all count:" << count;
    this->toH264->writeTailer();
    avformat_close_input(&this->pFormatContext);
}

