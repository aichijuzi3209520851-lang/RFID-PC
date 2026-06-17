#include "cameradialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

CameraDialog::CameraDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("摄像头拍照");
    setFixedSize(660, 520);
    setStyleSheet("QDialog { background-color: #0f172a; }");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(16);

    // 标题
    auto *titleLabel = new QLabel("📷  摄像头拍照");
    titleLabel->setObjectName("sectionTitle");
    titleLabel->setStyleSheet("color: #f1f5f9; font-size: 16px; font-weight: bold; background: transparent;");
    mainLayout->addWidget(titleLabel);

    // 预览区域：左侧摄像头 + 右侧拍照结果
    auto *previewLayout = new QHBoxLayout;
    previewLayout->setSpacing(16);

    // 摄像头实时预览
    auto *viewFrame = new QFrame;
    viewFrame->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }");
    viewFrame->setFixedSize(400, 360);
    auto *viewLayout = new QVBoxLayout(viewFrame);
    viewLayout->setContentsMargins(4, 4, 4, 4);

    m_viewfinder = new QCameraViewfinder;
    m_viewfinder->setStyleSheet("background: #000; border-radius: 8px;");
    viewLayout->addWidget(m_viewfinder);

    previewLayout->addWidget(viewFrame);

    // 右侧：拍照结果预览 + 按钮
    auto *rightLayout = new QVBoxLayout;
    rightLayout->setSpacing(12);

    m_previewLabel = new QLabel("等待拍照...");
    m_previewLabel->setObjectName("subtitle");
    m_previewLabel->setFixedSize(200, 200);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setStyleSheet(
        "color: #64748b; font-size: 13px; background: #1e293b; "
        "border: 2px dashed #334155; border-radius: 12px;");
    rightLayout->addWidget(m_previewLabel);

    rightLayout->addSpacing(8);

    m_captureBtn = new QPushButton("📸 拍照");
    m_captureBtn->setObjectName("primaryBtn");
    m_captureBtn->setMinimumHeight(40);
    rightLayout->addWidget(m_captureBtn);

    m_retakeBtn = new QPushButton("🔄 重拍");
    m_retakeBtn->setMinimumHeight(36);
    m_retakeBtn->setEnabled(false);
    rightLayout->addWidget(m_retakeBtn);

    m_confirmBtn = new QPushButton("✅ 确认使用");
    m_confirmBtn->setObjectName("successBtn");
    m_confirmBtn->setMinimumHeight(36);
    m_confirmBtn->setEnabled(false);
    rightLayout->addWidget(m_confirmBtn);

    rightLayout->addStretch();
    previewLayout->addLayout(rightLayout);

    mainLayout->addLayout(previewLayout);

    // 初始化摄像头
    m_camera = new QCamera(this);
    m_capture = new QCameraImageCapture(m_camera, this);

    m_camera->setViewfinder(m_viewfinder);
    m_camera->start();

    // 信号连接
    connect(m_captureBtn, &QPushButton::clicked, this, &CameraDialog::onCapture);
    connect(m_retakeBtn, &QPushButton::clicked, this, [this]() {
        m_hasCapture = false;
        m_previewLabel->setText("等待拍照...");
        m_previewLabel->setPixmap(QPixmap());
        m_previewLabel->setStyleSheet(
            "color: #64748b; font-size: 13px; background: #1e293b; "
            "border: 2px dashed #334155; border-radius: 12px;");
        m_captureBtn->setEnabled(true);
        m_retakeBtn->setEnabled(false);
        m_confirmBtn->setEnabled(false);
        m_camera->start();
    });
    connect(m_confirmBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_capture, &QCameraImageCapture::imageCaptured,
            this, &CameraDialog::onImageCaptured);
}

CameraDialog::~CameraDialog()
{
    m_camera->stop();
}

void CameraDialog::onCapture()
{
    m_capture->capture();
}

void CameraDialog::onImageCaptured(int id, const QImage &image)
{
    Q_UNUSED(id);
    m_captured = QPixmap::fromImage(image);
    // 缩放到预览大小
    QPixmap preview = m_captured.scaled(196, 196, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_previewLabel->setPixmap(preview);
    m_previewLabel->setStyleSheet(
        "background: #1e293b; border: 2px solid #06b6d4; border-radius: 12px;");

    m_hasCapture = true;
    m_captureBtn->setEnabled(false);
    m_retakeBtn->setEnabled(true);
    m_confirmBtn->setEnabled(true);
    m_camera->stop();
}
