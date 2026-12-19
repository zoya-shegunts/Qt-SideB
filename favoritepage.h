#ifndef FAVORITEPAGE_H
#define FAVORITEPAGE_H

#include <QWidget>
#include "database.h"

class QVBoxLayout;
class QScrollArea;
class QLabel;
class QPushButton;

class FavoritePage: public QWidget
{
    Q_OBJECT
public:
    explicit FavoritePage(Database& db, QWidget* parent = nullptr);
    void loadFavorites();
    void addFavorite(const Album& album);
    void changeCurrency(const QString& currency);
    void updateTotal();

signals:
    void closeFavoritePage();

private:
    Database& m_db;

    QLabel* m_totalLabel;
    QPushButton* m_orderButton;

    double totalUSD = 0.0;
    double totalAMD = 0.0;

    QVBoxLayout* m_cardsLayout;
    QScrollArea* m_scrollArea;
};

#endif // FAVORITEPAGE_H
