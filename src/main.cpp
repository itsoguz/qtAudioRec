#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>
#include <QMediaRecorder>
#include <QAudioInput>
#include <QMediaCaptureSession>
#include <QMediaFormat>

class AudioRecorderWidget : public QWidget {
    Q_OBJECT

public:
    AudioRecorderWidget(QWidget *parent = nullptr) : QWidget(parent) {
        setupUI();
        setupRecording();
    }

private slots:
    void toggleRecording() {
        if (m_recordButton->text() == "Record") {
            startRecording();
        } else {
            stopRecording();
        }
    }

private:
    void setupUI() {
        setWindowTitle("Audio Recorder");
        resize(300, 100);

        QVBoxLayout *layout = new QVBoxLayout(this);

        QLabel *titleLabel = new QLabel("Audio Recorder");
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setStyleSheet("font-size: 18px; color: blue;");
        layout->addWidget(titleLabel);

        m_recordButton = new QPushButton("Record");
        m_recordButton->setStyleSheet("font-size: 16px; color: white; background-color: green;");
        layout->addWidget(m_recordButton);

        connect(m_recordButton, &QPushButton::clicked, this, &AudioRecorderWidget::toggleRecording);
    }

    void setupRecording() {
        // Create audio input device
        m_audioInput = new QAudioInput(this);

        // Create media recorder
        m_mediaRecorder = new QMediaRecorder(this);

        // Create capture session and connect components
        m_captureSession = new QMediaCaptureSession(this);
        m_captureSession->setAudioInput(m_audioInput);
        m_captureSession->setRecorder(m_mediaRecorder);

        // Set up media format
        QMediaFormat format;
        format.setFileFormat(QMediaFormat::MP3);
        format.setAudioCodec(QMediaFormat::AudioCodec::MP3);
        m_mediaRecorder->setMediaFormat(format);

        // Connect signals
        connect(m_mediaRecorder, &QMediaRecorder::recorderStateChanged,
                this, &AudioRecorderWidget::onRecorderStateChanged);
        connect(m_mediaRecorder, &QMediaRecorder::errorOccurred,
                this, &AudioRecorderWidget::onRecorderError);
    }

    void startRecording() {
        QString defaultDir = QStandardPaths::writableLocation(QStandardPaths::MusicLocation);
        if (defaultDir.isEmpty()) {
            defaultDir = QDir::homePath();
        }

        QString outputFile = QFileDialog::getSaveFileName(this,
                                                          "Save Recording",
                                                          defaultDir + "/recording.mp3",
                                                          "Audio Files (*.mp3 *.wav *.m4a)");

        if (!outputFile.isEmpty()) {
            m_mediaRecorder->setOutputLocation(QUrl::fromLocalFile(outputFile));
            m_mediaRecorder->record();

            m_recordButton->setText("Stop");
            m_recordButton->setStyleSheet("font-size: 16px; color: white; background-color: red;");
            //showMinimized();

            qDebug() << "Recording started to:" << outputFile;
        }
    }

    void stopRecording() {
        m_mediaRecorder->stop();
    }

    void onRecorderStateChanged(QMediaRecorder::RecorderState state) {
        if (state == QMediaRecorder::StoppedState) {
            m_recordButton->setText("Record");
            m_recordButton->setStyleSheet("font-size: 16px; color: white; background-color: green;");
            //showNormal();
            qDebug() << "Recording stopped";
        }
    }

    void onRecorderError(QMediaRecorder::Error error, const QString &errorString) {
        qDebug() << "Recorder error:" << errorString;
        m_recordButton->setText("Record");
        m_recordButton->setStyleSheet("font-size: 16px; color: white; background-color: green;");
        //showNormal();
    }

    QPushButton *m_recordButton;
    QAudioInput *m_audioInput;
    QMediaRecorder *m_mediaRecorder;
    QMediaCaptureSession *m_captureSession;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    AudioRecorderWidget recorder;
    recorder.show();

    return app.exec();
}

#include "main.moc"
