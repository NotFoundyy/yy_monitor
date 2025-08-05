#include "camerathread.h"
#include <QDateTime>
#include <QDir>
cameraThread::cameraThread(QString video_path)
{
    this->video_path = video_path;
    this->videoIndex = -1;
    av_register_all();
    int res = this->openVideo();
    if(res != 0) return;
    res = findVideoStream();
    if(res != 0) return;
    res = openDecode();
    if(res != 0) return;
    prepareData();
    this->toH264 = new EncodeToH264();
    toH264->setWH(this->pCodeContext->width, this->pCodeContext->height);
    toH264->prepareEncoder();
}

int cameraThread::openVideo()
{
    avdevice_register_all();
    this->pFormatContext = avformat_alloc_context();
    AVInputFormat *fmt = av_find_input_format("dshow");
    //qDebug() << "open_camera";
    QString path = "video=" + video_path;
    //qDebug() << path;
    int res = avformat_open_input(&this->pFormatContext, path.toUtf8(), fmt, nullptr);
    if(res != 0){
        qDebug() << "open_camera fail";
        return -1;
    }
    if (this->pFormatContext == nullptr) {
        qDebug() << "pFormatContext is null!";
        return -1;
    }
    return 0;
}

int cameraThread::findVideoStream()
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
    if (this->pFormatContext == nullptr) {
        qDebug() << "pFormatContext is null!";
        return -1;
    }
    return 0;
}

int cameraThread::openDecode()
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
    if (this->videoIndex == -1 || this->pFormatContext->streams[videoIndex] == nullptr) {
        qDebug() << "Invalid video stream index or stream is null!";
        return -1;
    }
    return 0;
}

void cameraThread::prepareData()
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

    int numbyte = avpicture_get_size(AV_PIX_FMT_RGB32, this->pCodeContext->width, this->pCodeContext->height);
    this->buffer = (uint8_t *)av_malloc(numbyte *sizeof (uint8_t));

    avpicture_fill((AVPicture*)rgbPicture, buffer, AV_PIX_FMT_RGB32, this->pCodeContext->width, this->pCodeContext->height);

    this->pSWscontext = sws_getContext(this->pCodeContext->width, this->pCodeContext->height, this->pCodeContext->pix_fmt,
                   this->pCodeContext->width, this->pCodeContext->height, AV_PIX_FMT_RGB32,
                                       SWS_BICUBIC, nullptr, nullptr, nullptr);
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

QImage cameraThread::getCurrentFrame()
{
    int got_picture_ptr = -1;

    // 从视频流读取一帧数据
    int res = av_read_frame(this->pFormatContext, this->pkt);
    if (res < 0) {
        qDebug() << "Failed to read frame";
        return QImage();  // 返回空图像表示失败
    }

    if (this->pkt->stream_index == this->videoIndex) {
        // 解码视频帧
        res = avcodec_decode_video2(this->pCodeContext, this->picture, &got_picture_ptr, this->pkt);
        if (res < 0 || got_picture_ptr == 0) {
            av_packet_unref(this->pkt);
            return QImage();  // 如果解码失败，返回空图像
        }

        // 转换为 RGB 格式图像
        sws_scale(this->pSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                  this->rgbPicture->data, this->rgbPicture->linesize);

        // 将解码并转换后的图像数据包装成 QImage
        QImage img((uchar *)this->buffer, this->pCodeContext->width, this->pCodeContext->height, QImage::Format_RGB32);

        av_packet_unref(this->pkt);  // 释放当前 AVPacket

        return img;  // 返回解码后的当前帧图像
    }

    av_packet_unref(this->pkt);  // 如果不是视频流，则释放 AVPacket
    return QImage();  // 如果当前不是视频流帧，返回空图像
}

void cameraThread::run()
{
    QString getTime = MainModel::getInstance()->getTime();
    QString numberPart = getTime.left(getTime.indexOf("分钟"));  // 提取"分钟"前面的部分
    int time = numberPart.toInt() * 1200;
    int count = 0;
    int size = this->pCodeContext->width * this->pCodeContext->height;
    //qDebug() << "width:" << this->pCodeContext->width << ";height:" << this->pCodeContext->height;
    while(av_read_frame(this->pFormatContext, this->pkt) == 0){
        if(this->isInterruptionRequested()){
            break;
        }
        if(this->pkt->stream_index == this->videoIndex){
            int got_picture_ptr = -1;
            avcodec_decode_video2(this->pCodeContext, this->picture, &got_picture_ptr, this->pkt);
            if(got_picture_ptr != 0){
                sws_scale(this->pSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                          this->rgbPicture->data, this->rgbPicture->linesize);
                sws_scale(this->yuvpSWscontext, this->picture->data, this->picture->linesize, 0, this->picture->height,
                          this->yuvPicture->data, this->yuvPicture->linesize);
                this->toH264->encodeFrame(this->yuvPicture);
                if(count % time == 0){
                    this->toH264->writeTailer();

                    // 获取保存路径
                    QString path = MainModel::getInstance()->getVideoPath();
                    // 构造完整的文件路径
                    QString video_name = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".h264";
                    QString fullPath = path + "/" + video_name;  // 在路径后加上文件名
                    // 确保路径有效
                    if (path.isEmpty() || !QDir(path).exists()) {
                        qDebug() << "Invalid path:" << path;
                        return;
                    }
                    int res = MainModel::getInstance()->insertVideo(video_name, path, nullptr);
                    if(res < 0){
                        qDebug() << "insertVideo fail";
                    }

                    this->toH264->prepareEncoder();
                }
                this->img = QImage((uchar *)this->buffer, this->pCodeContext->width, this->pCodeContext->height,
                       QImage::Format_RGB32);
                emit sendImg(this->img);
                ++count;
            }
        }
        av_packet_unref(this->pkt);
    }
    this->toH264->writeTailer();
    //qDebug() << "all count:" << count;
    avformat_close_input(&this->pFormatContext);
}
