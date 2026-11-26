#include <QApplication>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QTimer>

class CountdownWindow : public QWidget
{
public:
    CountdownWindow()
    {
        setWindowTitle("Зворотний відлік до дати");
        resize(420, 220);

        dateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime().addDays(1), this);
        dateTimeEdit->setCalendarPopup(true);
        dateTimeEdit->setDisplayFormat("dd.MM.yyyy HH:mm:ss");

        statusLabel = new QLabel("Вибери дату й час, тоді натисни Start.", this);
        statusLabel->setWordWrap(true);

        startButton = new QPushButton("Start", this);
        stopButton = new QPushButton("Stop", this);
        restartButton = new QPushButton("Restart", this);

        auto *layout = new QVBoxLayout(this);
        layout->addWidget(new QLabel("Дата та час завершення:", this));
        layout->addWidget(dateTimeEdit);
        layout->addWidget(statusLabel);
        layout->addWidget(startButton);
        layout->addWidget(stopButton);
        layout->addWidget(restartButton);

        timer = new QTimer(this);
        timer->setInterval(1000);

        connect(startButton, &QPushButton::clicked, this, [this]() {
            startCountdown();
        });
        connect(stopButton, &QPushButton::clicked, this, [this]() {
            timer->stop();
            statusLabel->setText("Відлік зупинено.");
        });
        connect(restartButton, &QPushButton::clicked, this, [this]() {
            startCountdown();
        });
        connect(timer, &QTimer::timeout, this, [this]() {
            updateCountdown();
        });
        connect(dateTimeEdit, &QDateTimeEdit::dateTimeChanged, this, [this]() {
            notified = false;
            if (timer->isActive())
                updateCountdown();
        });
    }

private:
    QDateTimeEdit *dateTimeEdit;
    QLabel *statusLabel;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *restartButton;
    QTimer *timer;
    bool notified = false;

    void startCountdown()
    {
        notified = false;

        if (dateTimeEdit->dateTime() <= QDateTime::currentDateTime()) {
            timer->stop();
            statusLabel->setText("Вибрані дата й час уже минули. Задай майбутній час.");
            return;
        }

        timer->start();
        updateCountdown();
    }

    void updateCountdown()
    {
        const QDateTime now = QDateTime::currentDateTime();
        const QDateTime target = dateTimeEdit->dateTime();
        const qint64 secondsLeft = now.secsTo(target);

        if (secondsLeft <= 0) {
            timer->stop();
            statusLabel->setText("Час настав!");

            if (!notified) {
                notified = true;
                QApplication::beep();
                QMessageBox::information(this, "Завершено", "Вибрана дата й час настали!");
            }
            return;
        }

        const qint64 days = secondsLeft / 86400;
        const qint64 hours = (secondsLeft % 86400) / 3600;
        const qint64 minutes = (secondsLeft % 3600) / 60;
        const qint64 seconds = secondsLeft % 60;

        statusLabel->setText(
            QString("Залишилося: %1 дн. %2 год. %3 хв. %4 с.")
            .arg(days).arg(hours).arg(minutes).arg(seconds)
        );
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    CountdownWindow window;
    window.show();
    return app.exec();
}
