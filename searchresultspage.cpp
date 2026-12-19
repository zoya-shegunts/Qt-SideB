#include "searchresultspage.h"
#include <QGridLayout>
#include <QScrollArea>
#include "albumcard.h"

SearchResultsPage::SearchResultsPage(QWidget *parent)
    : QWidget{parent}
{
    m_albumsLayout = new QGridLayout;
    m_albumsLayout->setAlignment(Qt::AlignTop);

    QWidget* albumsContainer = new QWidget;
    albumsContainer->setLayout(m_albumsLayout);
    albumsContainer->setObjectName("scroll");

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidget(albumsContainer);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_scrollArea);

    setStyleSheet(R"(
    QFrame {
        background-color: #2f2236;
        border-radius: 10px;
    }

    QWidget#scroll {
        background-color: #a091a3;
        border-radius: 15px;
    }
    )");
}

void SearchResultsPage::displayCards(const QList<AlbumCard*>& cards)
{
    int i = 0;

    for (AlbumCard* card : cards) {
        int row = i / 4;
        int column = i % 4;

        m_albumsLayout->addWidget(card, row, column);
        i++;
    }
}

void SearchResultsPage::clearCards()
{
    while (QLayoutItem* item = m_albumsLayout->takeAt(0)) {
        delete item;
    }
}