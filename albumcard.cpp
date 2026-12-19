#include "albumcard.h"
#include <QLabel>
#include <QToolButton>
#include <QGridLayout>
#include <QPixmap>
#include <QCheckBox>
#include "database.h"


AlbumCard::AlbumCard(const Album& album, Database& db, bool favoritePageCard, QWidget *p)
    :QWidget(p)
    ,m_favoritePageCard(favoritePageCard)
    ,m_album(album)
    ,m_db(db)
{
    setAttribute(Qt::WA_StyledBackground, true);

    //Creation
    m_albumName = new QLabel(album.name);
    m_albumName->setObjectName("albumName");
    m_albumName->setMaximumWidth(200);
    m_albumName->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);

    m_artistName = new QLabel(album.artist);
    m_artistName->setObjectName("artistName");

    m_genre = new QLabel(album.genre);
    m_genre->setObjectName("genre");

    m_priceUSD = new QLabel(QString::number(album.priceUSD) + "$");
    m_priceAMD = new QLabel(QString::number(album.priceAMD) + "֏");
    m_priceUSD->setObjectName("price");
    m_priceAMD->setObjectName("price");

    m_cover = new QLabel();
    m_cover->setFixedSize(215, 215);
    m_checked = new QCheckBox();
    m_checked->setChecked(true);

    m_albumName->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_artistName->setTextInteractionFlags(Qt::TextSelectableByMouse);

    QPixmap cover(album.imagePath);

    if (cover.isNull()) {
        qDebug() << "Could not load image:" << album.imagePath;
    }

    m_cover->setPixmap(cover.scaled(
        200, 200,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        ));

    m_cover->setAlignment(Qt::AlignCenter);

    m_favorites = new QToolButton();
    isFavorite = m_db.isFavorite(m_album.id);
    m_favorites->setText(isFavorite ? "♥︎" : "♡");
    m_favorites->setFixedSize(20, 20);

    //Layout
    if(!m_favoritePageCard) {
        setFixedHeight(400);
        QVBoxLayout* mainLyt = new QVBoxLayout(this);
        mainLyt->addWidget(m_favorites);
        mainLyt->addWidget(m_cover, 0, Qt::AlignHCenter);
        mainLyt->addWidget(m_albumName);
        mainLyt->addWidget(m_artistName);
        mainLyt->addWidget(m_genre);
        mainLyt->addStretch();
        mainLyt->addWidget(m_priceAMD, 0, Qt::AlignRight);
        mainLyt->addWidget(m_priceUSD, 0, Qt::AlignRight);
        m_priceUSD->hide();
    }
    else{
        setFixedHeight(210);
        setFixedWidth(450);
        QHBoxLayout* mainLyt = new QHBoxLayout(this);
        mainLyt->addWidget(m_checked);
        mainLyt->addWidget(m_cover, 0, Qt::AlignVCenter);
        m_cover->setAlignment(Qt::AlignLeft);

        QVBoxLayout* infoLyt = new QVBoxLayout;
        infoLyt->addWidget(m_albumName);
        infoLyt->addWidget(m_artistName);
        infoLyt->addWidget(m_genre);
        infoLyt->addWidget(m_priceAMD);
        infoLyt->addWidget(m_priceUSD);
        m_priceUSD->hide();

        mainLyt->addLayout(infoLyt);
    }

    //Connection
    connect(m_favorites, &QToolButton::clicked, this, [this] {

        if (!isFavorite)
        {
            if (m_db.addFavorite(m_album.id))
            {
                m_favorites->setText("♥︎");
                isFavorite = true;
            }
            emit albumHearted(m_album);

        }
        else{
            if (m_db.removeFavorite(m_album.id))
            {
                m_favorites->setText("♡");
                isFavorite = false;
            }
            emit albumUnhearted(m_album);

        }
    });

    connect(m_checked, &QCheckBox::checkStateChanged, this, [this](bool checked) {
        //qDebug() << "Checkbox toggled:" << checked;
                emit selectionChanged(checked);
            });

    setStyleSheet(R"(
        AlbumCard {
            background-color: rgb(99, 89,104);
            border: 1px solid #D8C9DC;
            border-radius: 15px;
        }

        QLabel {
            font: "Futura";
            background-color: rgb(99, 89,104);
        }

        QToolButton {
            background-color: #a091a3;
            border: none;
            border-radius: 3px;
        }

        QLabel#albumName {
            font-size: 20px;
            font-weight: bold;
        }

        QLabel#artistName {
            font-size: 13px;
        }

        QLabel#genre {
            font-size: 11px;
            font-style: italic;
        }

        QLabel#price {
            color: #efeef4;
            font-size: 16px;
            font-weight: bold;
        }

        )");
}

void AlbumCard::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        qDebug() << "Emitting albumClicked";
        emit albumClicked(m_album);
        qDebug() << "Clicked card:" << this << m_album.name;
    }

    QWidget::mousePressEvent(event);
}

void AlbumCard::enterEvent(QEnterEvent* event)
{
    QPixmap pixmap(m_album.imagePath);

    m_cover->setPixmap(
        pixmap.scaled(220, 220,
                      Qt::KeepAspectRatio,
                      Qt::SmoothTransformation)
        );
    setCursor(Qt::PointingHandCursor);
    QWidget::enterEvent(event);
}

void AlbumCard::leaveEvent(QEvent* event)
{
    QPixmap pixmap(m_album.imagePath);

    m_cover->setPixmap(
        pixmap.scaled(200, 200,
                      Qt::KeepAspectRatio,
                      Qt::SmoothTransformation)
        );
    setCursor(Qt::ArrowCursor);
    QWidget::leaveEvent(event);
}

void AlbumCard::changeCurrency(const QString& currency){
    if(currency == "AMD"){
        m_priceUSD->hide();
        m_priceAMD->show();
    }
    else if(currency == "USD"){
        m_priceAMD->hide();
        m_priceUSD->show();
    }
}

void AlbumCard::setFavorite(bool favorite)
{
    isFavorite = favorite;
    m_favorites->setText(isFavorite ? "♥︎" : "♡");
}

bool AlbumCard::isSelected() const
{
    return m_checked->isChecked();
}