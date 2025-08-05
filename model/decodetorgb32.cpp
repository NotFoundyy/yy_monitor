#include "decodetorgb32.h"

DecodeToRGB32::DecodeToRGB32()
{
    av_register_all();
    this->videoIndex = -1;
}
//打开视频
int DecodeToRGB32::openVideo(QString video_path)
{
    this->pFormatContext = avformat_alloc_context();
    int res = avformat_open_input(&this->pFormatContext, video_path.toUtf8(), nullptr, nullptr);
    if(res != 0){
        qDebug() << "open_input fail";
        return -1;
    }
    return 0;
}

int DecodeToRGB32::findVideoStream()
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

int DecodeToRGB32::openDecode()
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

void DecodeToRGB32::prepareData()
{
    this->pkt = (AVPacket *)malloc(sizeof (AVPacket));

    this->picture = av_frame_alloc();
    this->rgbPicture = av_frame_alloc();
    this->yuvPicture = av_frame_alloc();

    this->picture->width = this->pCodeContext->width;
    this->picture->height = this->pCodeContext->height;
    this->picture->format = this->pCodeContext->pix_fmt;

    this->rgbPicture->width = this->pCodeContext->width;
    this->rgbPicture->height = this->pCodeContext->height;
    this->rgbPicture->format = this->pCodeContext->pix_fmt;

    this->yuvPicture->width = this->pCodeContext->width;
    this->yuvPicture->height = this->pCodeContext->height;
    this->yuvPicture->format = this->pCodeContext->pix_fmt;

    int numbyte = avpicture_get_size(AV_PIX_FMT_RGB32, this->pCodeContext->width, this->pCodeContext->height);
    this->buffer = (uint8_t *)av_malloc(numbyte *sizeof (uint8_t));

    avpicture_fill((AVPicture*)rgbPicture, buffer, AV_PIX_FMT_RGB32, this->pCodeContext->width, this->pCodeContext->height);

    this->pSWscontext = sws_getContext(this->pCodeContext->width, this->pCodeContext->height, this->pCodeContext->pix_fmt,
                   this->pCodeContext->width, this->pCodeContext->height, AV_PIX_FMT_RGB32,
                   SWS_BICUBIC, nullptr, nullptr, nullptr);

    int numyuv = avpicture_get_size(AV_PIX_FMT_YUV420P, this->pCodeContext->width, this->pCodeContext->height);
    this->yuvbuffer = (uint8_t *)av_malloc(numyuv *sizeof (uint8_t));
    avpicture_fill((AVPicture *)yuvPicture, yuvbuffer, AV_PIX_FMT_YUV420P,
                   this->pCodeContext->width, this->pCodeContext->height);
    this->yuvpSWscontext = sws_getContext(this->pCodeContext->width, this->pCodeContext->height, this->pCodeContext->pix_fmt,
                                          this->pCodeContext->width, this->pCodeContext->height, AV_PIX_FMT_YUV420P,
                                          SWS_BICUBIC, nullptr, nullptr, nullptr);
}

void DecodeToRGB32::decodeRGB()
{
//    char filename[20] = "save.yuv";
//    FILE *fp = fopen(filename, "wb+");
    int count = 0;
    int size = this->pCodeContext->width * this->pCodeContext->height;
    qDebug() << "width:" << this->pCodeContext->width << ";height:" << this->pCodeContext->height;
    while(av_read_frame(this->pFormatContext, this->pkt) == 0){
        if(this->pkt->stream_index == this->videoIndex){
            int got_picture_ptr = -1;
            avcodec_decode_video2(this->pCodeContext, this->picture, &got_picture_ptr, this->pkt);
            if(got_picture_ptr != 0){
                sws_scale(this->pSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                          this->rgbPicture->data, this->rgbPicture->linesize);

                sws_scale(this->yuvpSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                          this->yuvPicture->data, this->yuvPicture->linesize);

//                fwrite(this->yuvPicture->data[0], size, 1, fp);
//                fwrite(this->yuvPicture->data[1], size/4, 1, fp);
//                fwrite(this->yuvPicture->data[2], size/4, 1, fp);
//                this->img = QImage((uchar *)this->buffer, this->pCodeContext->width, this->pCodeContext->height,
//                       QImage::Format_RGB32);
//                if(count % 25 == 0)
//                    this->img.save(QString("save%1.png").arg(count));
                ++count;
            }
        }
        av_packet_unref(this->pkt);
    }
//    fclose(fp);
    qDebug() << "all count:" << count;
    avformat_close_input(&this->pFormatContext);
}



