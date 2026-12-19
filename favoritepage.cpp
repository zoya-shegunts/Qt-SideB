#include "favoritepage.h"
#include "albumcard.h"

#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QPropertyAnimation>

#include <QLayoutItem>


FavoritePage::FavoritePage(Database& db, QWidget* parent)
    : QWidget(parent)
    , m_db(db)
{
    QLabel* title = new QLabel("Favorites");
    QFont logoFont = title->font();
    logoFont.setFamily("Futura");
    logoFont.setPointSize(30);
    logoFont.setWeight(QFont::Bold);
    title->setFont(logoFont);

    QToolButton* closeButton = new QToolButton;
    closeButton->setText("✕");
    closeButton->setFixedSize(25, 25);

    m_totalLabel = new QLabel("Total: 0 ֏");
    m_orderButton = new QPushButton("Order Now");
    m_totalLabel->setMinimumHeight(40);
    m_orderButton->setMinimumHeight(40);


    QHBoxLayout* headerLayout = new QHBoxLayout;
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(closeButton);

    QWidget* cardsContainer = new QWidget;
    m_cardsLayout = new QVBoxLayout(cardsContainer);
    m_cardsLayout->setAlignment(Qt::AlignTop);
    m_cardsLayout->setSpacing(10);
    m_cardsLayout->setContentsMargins(10, 10, 10, 10);

    cardsContainer->setObjectName("scroll");

    m_scrollArea = new QScrollArea;
    m_scrollArea->setWidget(cardsContainer);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

    QHBoxLayout* bottomLayout = new QHBoxLayout;
    bottomLayout->addWidget(m_totalLabel);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_orderButton);

    QFrame* bottomFrame = new QFrame(this);
    bottomFrame->setLayout(bottomLayout);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(m_scrollArea);
    mainLayout->addWidget(bottomFrame);

    loadFavorites();

    //connections

    connect(closeButton, &QToolButton::clicked, this, [this]{
        emit closeFavoritePage();
    });

    setStyleSheet(R"(
    QFrame {
        background-color: #2f2236;
        border-radius: 10px;
    }

    QWidget#scroll {
        background-color: #a091a3;
        border-radius: 15px;
    }
    QToolButton {
        background-color: #60a091a3;
        border: none;
        border-radius: 3px;
        font-size: 13px;
    }
    )");
}

void FavoritePage::loadFavorites()
{
    totalAMD = 0;
    totalUSD = 0;
    // deleting items

    while (QLayoutItem* item = m_cardsLayout->takeAt(0))
    {
        if (QWidget* widget = item->widget())
            widget->deleteLater();

        delete item;
    }

    const QList<Album> favAlbums = m_db.getFavorites();
    for (const Album& album : favAlbums) {
        addFavorite(album);
    }
    updateTotal();
}

void FavoritePage::addFavorite(const Album& album)
{
    AlbumCard* card = new AlbumCard(album, m_db, true);

    connect(card, &AlbumCard::albumUnhearted, this, [this] {

                loadFavorites();
            });

    connect(card, &AlbumCard::selectionChanged, this, [this, card](bool checked) {
         qDebug() << "Checkbox changed:" << checked;
                if (checked) {
                    totalAMD += card->getAlbum().priceAMD;
                    totalUSD += card->getAlbum().priceUSD;
                }
                else {
                    totalAMD -= card->getAlbum().priceAMD;
                    totalUSD -= card->getAlbum().priceUSD;
                }

                updateTotal();
            });
    m_cardsLayout->addWidget(card);

    if (card->isSelected()) {
        totalAMD += album.priceAMD;
        totalUSD += album.priceUSD;
    }
    updateTotal();
}

void FavoritePage::changeCurrency(const QString& currency)
{
    for (int i = 0; i < m_cardsLayout->count(); i++) {
        AlbumCard* card = qobject_cast<AlbumCard*>(m_cardsLayout->itemAt(i)->widget());

        if (card){
            card->changeCurrency(currency);
        }
    }
}

void FavoritePage::updateTotal()
{
    m_totalLabel->setText(
        "Total: " + QString::number(totalAMD) + " ֏ / $" +
        QString::number(totalUSD, 'f', 2)
        );
}

