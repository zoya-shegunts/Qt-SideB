#include "albumdetailspage.h"
#include <QLabel>
#include <QSpinBox>
#include <QToolButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPixmap>
#include <database.h>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QGraphicsOpacityEffect>

AlbumDetailsPage::AlbumDetailsPage(const Album& selectedAlbum, Database& db, QWidget* parent)
    : QWidget(parent)
    , m_selectedAlbum(selectedAlbum)
    , m_db(db)
{
    //creation
    m_cover = new QLabel();
    m_artistalbum = new QLabel(selectedAlbum.artist + " - " + selectedAlbum.name);
    m_artistalbum->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_artistalbum->setObjectName("name");
    m_artistalbum->setMaximumWidth(1000);
    m_artistalbum->setWordWrap(true);
    m_artistalbum->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);

    m_favorites = new QToolButton;
    isFavorite = m_db.isFavorite(m_selectedAlbum.id);
    m_favorites->setText(isFavorite ? "♥︎" : "♡");
    m_favorites->setFixedSize(40,40);

    m_priceAMD = new QLabel(QString::number(m_selectedAlbum.priceAMD) + " ֏");
    m_priceUSD = new QLabel(QString::number(m_selectedAlbum.priceUSD) + " $");

    m_inclusion = new QTextEdit;
    m_inclusion->insertPlainText(selectedAlbum.inclusion);
    m_inclusion->setReadOnly(true);

    m_tracklist = new QTextEdit;
    m_tracklist->insertPlainText(selectedAlbum.tracklist);
    m_tracklist->setFixedSize(400, 150);
    m_tracklist->setReadOnly(true);

    m_productDetails = new QTextEdit;
    m_productDetails->insertPlainText(selectedAlbum.productDetails);
    m_productDetails->setReadOnly(true);


    //Layout
    QVBoxLayout* albumInfoLyt = new QVBoxLayout();
    albumInfoLyt->addWidget(m_artistalbum);
    m_artistalbum->setAlignment(Qt::AlignRight);
    albumInfoLyt->addWidget(m_favorites, 0, Qt::AlignRight);
    albumInfoLyt->addWidget(m_priceAMD, 0, Qt::AlignRight);
    albumInfoLyt->addWidget(m_priceUSD, 0, Qt::AlignRight);

    QGridLayout* albumPackageLyt  = new QGridLayout;
    QLabel *inclusionText, *productDetailsText;
    inclusionText = new QLabel("Inclusion");
    productDetailsText = new QLabel("Product Details");
    albumPackageLyt->addWidget(inclusionText, 0, 0);
    albumPackageLyt->addWidget(productDetailsText, 0, 1);
    albumPackageLyt->addWidget(m_inclusion, 1, 0);
    albumPackageLyt->addWidget(m_productDetails, 1, 1);

    albumInfoLyt->addLayout(albumPackageLyt);
    albumInfoLyt->addStretch();

    QVBoxLayout* leftLyt  = new QVBoxLayout();

    QPixmap cover(selectedAlbum.imagePath);

    if (cover.isNull()) {
        qDebug() << "Could not load image:" << selectedAlbum.imagePath;
    }

    m_cover->setPixmap(cover.scaled(
        400, 400,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        ));

    m_cover->setAlignment(Qt::AlignLeft); // might delete

    leftLyt->addWidget(m_cover);

    QVBoxLayout* tracklistLyt = new QVBoxLayout;
    QLabel* tracklistText;
    tracklistText = new QLabel("Tracklist");
    tracklistLyt->addWidget(tracklistText);
    tracklistLyt->addWidget(m_tracklist);

    leftLyt->addLayout(tracklistLyt);

    QHBoxLayout* mainLyt = new QHBoxLayout(this);
    mainLyt->addLayout(leftLyt);
    mainLyt->addLayout(albumInfoLyt);

    //Connection
    connect(m_favorites, &QToolButton::clicked,
            this, [this] {
                if (!isFavorite) {
                    emit albumHearted(m_selectedAlbum);

                    isFavorite = true;
                    m_favorites->setText("♥︎");

                    playHeartBurst();
                }
                else {
                    emit albumUnhearted(m_selectedAlbum);

                    isFavorite = false;
                    m_favorites->setText("♡");
                }
            });

    setStyleSheet(R"(
    QLabel {
        font-weight: Bold;
        font-size: 20px;
    }

    QLabel#name {
        font-family: "Futura";
        font-size: 36px;
        font-weight: Bold;
    }

    QTextEdit {
        font-family: "Futura";
        font-size: 15px;
        font-style: italic;
        border: 2px solid #2f2236;
        border-radius: 10px;
        padding: 8px;
        background-color: #c0b0c4;
    }

    QToolButton {
        background-color: #c0b0c4;
        color: #2f2236;
        border: 1px solid #2f2236;
        border-radius: 10px;
        font-size: 20px;
    }
    )");
}

void AlbumDetailsPage::playHeartBurst()
{
    QList<QPoint> directions = {
        {-30, -35},
        {0, -45},
        {30, -35},
        {-40, 0},
        {40, 0},
        {-25, 30},
        {25, 30},
        {0, 40}
    };

    QPoint center = m_favorites->mapTo(
        this, m_favorites->rect().center()
        );

    for (const QPoint& direction : directions) {

        QLabel* heart = new QLabel("♥", this);
        heart->setStyleSheet(
            "color: #E85D75;"
            "font-size: 15px;"
            "background: transparent;"
            );

        heart->setFixedSize(20, 20);
        heart->setAlignment(Qt::AlignCenter);

        QPoint startPos = center - QPoint(10, 10);

        heart->move(startPos);
        heart->show();
        heart->raise();

        auto* effect = new QGraphicsOpacityEffect(heart);
        heart->setGraphicsEffect(effect);

        auto* animation = new QParallelAnimationGroup(this);

        auto* move = new QPropertyAnimation(heart, "pos");
        move->setDuration(550);
        move->setStartValue(startPos);
        move->setEndValue(startPos + direction);
        move->setEasingCurve(QEasingCurve::OutCubic);

        auto* fade = new QPropertyAnimation(effect, "opacity");
        fade->setDuration(550);
        fade->setStartValue(1.0);
        fade->setEndValue(0.0);
        //fade->setEasingCurve(QEasingCurve::OutCubic);

        animation->addAnimation(move);
        animation->addAnimation(fade);

        connect(animation, &QParallelAnimationGroup::finished,
                heart, &QLabel::deleteLater);

        connect(animation, &QParallelAnimationGroup::finished,
                animation, &QParallelAnimationGroup::deleteLater);

        animation->start();
    }
}

void AlbumDetailsPage::changeCurrency(const QString& currency)
{
    if (currency == "AMD") {
        m_priceAMD->show();
        m_priceUSD->hide();
    }
    else if (currency == "USD") {
        m_priceAMD->hide();
        m_priceUSD->show();
    }
}