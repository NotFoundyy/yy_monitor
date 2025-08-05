#include "playthread.h"

PlayThread::PlayThread(QString video_path)
{
    this->speed = 40;
    this->video_path = video_path;
    this->videoIndex = -1;
    this->playStatus = true;
    av_register_all();
    int res = this->openVideo();
    if(res != 0) return;
    res = findVideoStream();
    if(res != 0) return;
    res = openDecode();
    if(res != 0) return;
    prepareData();
}

int PlayThread::openVideo()
{
    this->pFormatContext = avformat_alloc_context();
    int res = avformat_open_input(&this->pFormatContext, video_path.toUtf8(), nullptr, nullptr);
    if(res != 0){
        qDebug() << "open_input fail";
        return -1;
    }
    return 0;
}

int PlayThread::findVideoStream()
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

int PlayThread::openDecode()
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

void PlayThread::prepareData()
{
    this->pkt = (AVPacket *)malloc(sizeof (AVPacket));

    this->picture = av_frame_alloc();
    this->rgbPicture = av_frame_alloc();

    this->picture->width = this->pCodeContext->width;
    this->picture->height = this->pCodeContext->height;
    this->picture->format = this->pCodeContext->pix_fmt;

    this->rgbPicture->width = this->pCodeContext->width;
    this->rgbPicture->height = this->pCodeContext->height;
    this->rgbPicture->format = this->pCodeContext->pix_fmt;

    int numbyte = avpicture_get_size(AV_PIX_FMT_RGB32, this->pCodeContext->width, this->pCodeContext->height);
    this->buffer = (uint8_t *)av_malloc(numbyte *sizeof (uint8_t));

    avpicture_fill((AVPicture*)rgbPicture, buffer, AV_PIX_FMT_RGB32, this->pCodeContext->width, this->pCodeContext->height);

    this->pSWscontext = sws_getContext(this->pCodeContext->width, this->pCodeContext->height, this->pCodeContext->pix_fmt,
                   this->pCodeContext->width, this->pCodeContext->height, AV_PIX_FMT_RGB32,
                   SWS_BICUBIC, nullptr, nullptr, nullptr);
}

void PlayThread::run()
{
    int count = 0;
    int size = this->pCodeContext->width * this->pCodeContext->height;
    //qDebug() << "width:" << this->pCodeContext->width << ";height:" << this->pCodeContext->height;

    // 一直运行直到中断
    while (!isInterruptionRequested()) {
        int result = av_read_frame(this->pFormatContext, this->pkt);

        if (result < 0) {
            // 如果读取失败（即视频播放完毕），就重新打开视频文件
            //qDebug() << "End of video, restarting playback.";

            // 清理和重新初始化视频资源
            av_packet_unref(this->pkt);  // 清理上一个包
            avformat_close_input(&this->pFormatContext);  // 关闭当前视频流
            openVideo();  // 重新打开视频
            findVideoStream();  // 重新查找视频流
            openDecode();  // 重新打开解码器
            prepareData();  // 重新准备数据

            // 从头开始播放
            continue;
        }

        // 检查是否中断
        if (this->isInterruptionRequested()) {
            break;
        }

        // 如果当前包是视频流，进行解码和显示
        if (this->pkt->stream_index == this->videoIndex) {
            int got_picture_ptr = -1;
            avcodec_decode_video2(this->pCodeContext, this->picture, &got_picture_ptr, this->pkt);

            if (got_picture_ptr != 0) {
                sws_scale(this->pSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                          this->rgbPicture->data, this->rgbPicture->linesize);
                this->img = QImage((uchar *)this->buffer, this->pCodeContext->width, this->pCodeContext->height,
                                   QImage::Format_RGB32);
                emit sendImg(this->img);  // 发送图像信号
                msleep(this->speed);  // 控制播放速度
                ++count;
            }
        }
        av_packet_unref(this->pkt);  // 释放AVPacket，准备下一帧
    }

    qDebug() << "all count:" << count;  // 输出总播放帧数
    avformat_close_input(&this->pFormatContext);  // 关闭视频流
}

