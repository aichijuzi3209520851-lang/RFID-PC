#ifndef CAMERADIALOG_H
#define CAMERADIALOG_H

#include <QDialog>
#include <QCamera>
#include <QCameraViewfinder>
#include <QCameraImageCapture>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>

class CameraDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CameraDialog(QWidget *parent = nullptr);
    ~CameraDialog();

    QPixmap capturedPixmap() const { return m_captured; }

private slots:
    void onCapture();
    void onImageCaptured(int id, const QImage &image);

private:
    QCamera *m_camera;
    QCameraViewfinder *m_viewfinder;
    QCameraImageCapture *m_capture;
    QLabel *m_previewLabel;
    QPushButton *m_captureBtn;
    QPushButton *m_retakeBtn;
    QPushButton *m_confirmBtn;
    QPixmap m_captured;
    bool m_hasCapture = false;
};

#endif // CAMERADIALOG_H
