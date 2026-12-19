#include "sideb.h"
#include "albumcard.h"
#include "database.h"
#include "albumdetailspage.h"
#include "favoritepage.h"
#include "searchresultspage.h"
#include "settingswindow.h"
#include "theme.h"

#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QCompleter>
#include <QStringList>
#include <QStackedWidget>
#include <QToolButton>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QMessageBox>
#include <QMovie>
#include <QGraphicsDropShadowEffect>
#include <QSequentialAnimationGroup>
#include <QResizeEvent>
#include <QShortcut>
#include <QKeySequence>
#include <QSettings>

SideB::SideB(Database& db, QWidget* parent)
    : QWidget(parent)
    , m_db(db)
{

    setObjectName("mainWindow");

    resize(1500, 900);
    setMinimumSize(900, 600);
    create();
    layout();

    m_favoritePage = new FavoritePage(m_db, this);
    m_favoritePage->setFixedWidth(500);
    m_favoritePage->setGeometry(width(), 0, 500, height()-60);

    connect();

    setStyleSheet(Theme::light);

    QSettings settings("SideB", "SideB");
    bool startupAnimation = settings.value("startupAnimation", true).toBool();

    m_intro = new QLabel(this);
    m_intro->setStyleSheet("background-color: #2f2236;");
    m_movie = new QMovie(":/images/SideB_intro.gif");
    m_movie->setParent(this);

    m_intro->setMovie(m_movie);
    m_intro->setAlignment(Qt::AlignCenter);

    m_intro->setGeometry(rect());
    m_intro->raise();
    m_intro->setScaledContents(true);

    QObject::connect(m_movie, &QMovie::frameChanged, this, [this](int frame) {
        if (frame == m_movie->frameCount() - 3) {
            m_intro->hide();
            m_movie->stop();
        }
    });

    if (startupAnimation) {
        qDebug() << m_movie->frameCount();
        m_intro->show();
        m_intro->raise();
        m_movie->start();
    }
    else {
        qDebug() << m_movie->frameCount();
        m_intro->hide();
    }

}

void SideB::create()
{
    m_logo = new QLabel(" Side B ");
    m_logo->setAlignment(Qt::AlignHCenter);

    QFont logoFont = m_logo->font();
    logoFont.setFamily("Galvji");
    logoFont.setWeight(QFont::Bold);
    logoFont.setLetterSpacing(QFont::AbsoluteSpacing, -11);
    m_logo->setFont(logoFont);

    m_logo->setObjectName("logo");

    QGraphicsDropShadowEffect* glow = new QGraphicsDropShadowEffect(m_logo);

    glow->setBlurRadius(0);
    glow->setColor(QColor("#800020"));
    glow->setOffset(0, 0);

    m_logo->setGraphicsEffect(glow);

    QPropertyAnimation* glowIn = new QPropertyAnimation(glow, "blurRadius");
    glowIn->setDuration(1000);
    glowIn->setStartValue(0);
    glowIn->setEndValue(70);
    glowIn->setEasingCurve(QEasingCurve::InOutSine);

    QPropertyAnimation* glowOut = new QPropertyAnimation(glow, "blurRadius");
    glowOut->setDuration(1000);
    glowOut->setStartValue(70);
    glowOut->setEndValue(0);
    glowOut->setEasingCurve(QEasingCurve::InOutSine);

    QSequentialAnimationGroup* pulse = new QSequentialAnimationGroup(this);
    pulse->addAnimation(glowIn);
    pulse->addAnimation(glowOut);
    pulse->setLoopCount(-1);

    pulse->start();

    m_about_sideb = new QPushButton("About SideB");
    m_settings = new QPushButton("Settings");
    m_favorites = new QPushButton("♡");
    m_back = new QToolButton;
    m_back->setIcon(
        style()->standardIcon(QStyle::SP_ArrowBack)
        );
    m_currency = new QComboBox();
    m_currency->addItem("AMD");
    m_currency->addItem("USD");

    m_back->setFixedWidth(35);
    m_about_sideb->setFixedWidth(130);
    m_settings->setFixedWidth(110);
    m_currency->setFixedWidth(130);
    m_favorites->setFixedWidth(130);

    m_albumName = new QLineEdit();
    m_albumName->setPlaceholderText("Search...");
    m_albumName->setClearButtonEnabled(true);
    m_albumName->setFocusPolicy(Qt::ClickFocus);
    m_search = new QPushButton("Search");

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName("pages");

    m_explorePage = new QWidget();
    m_pages->addWidget(m_explorePage);
    m_explorePage->setObjectName("explorepage");

    m_scrollArea = new QScrollArea;
    m_scrollArea->setObjectName("scroll");
    m_searchResultsPage = new SearchResultsPage(this);
    m_pages->addWidget(m_searchResultsPage);
    m_settingsWindow = new SettingsWindow;
    m_pages->addWidget(m_settingsWindow);

    QList<Album> albums = m_db.getAlbums();

    QStringList albumNames;

    for (const Album& album : albums) {
        albumNames << album.name + " — " + album.artist;
    }

    QCompleter* completer = new QCompleter(albumNames, this);

    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    completer->setCompletionMode(QCompleter::PopupCompletion);

    m_albumName->setCompleter(completer);
    m_pages->setCurrentWidget(m_explorePage);
}

void SideB::layout()
{
    QGridLayout* menuBar = new QGridLayout;

    QHBoxLayout* leftMenu = new QHBoxLayout;
    leftMenu->addWidget(m_back);
    m_back->hide();
    leftMenu->addWidget(m_about_sideb);
    leftMenu->addWidget(m_settings);
    leftMenu->addStretch();

    QHBoxLayout* rightMenu = new QHBoxLayout;
    rightMenu->addStretch();
    rightMenu->addWidget(m_currency);
    rightMenu->addWidget(m_favorites);

    menuBar->addLayout(leftMenu, 0, 0, Qt::AlignBottom);
    menuBar->addWidget(m_logo, 0, 1, Qt::AlignCenter);
    menuBar->addLayout(rightMenu, 0, 2, Qt::AlignBottom);

    QWidget* headerWidget = new QWidget(this);
    headerWidget->setMinimumWidth(1200);
    headerWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    headerWidget->setObjectName("header");
    QVBoxLayout* header = new QVBoxLayout(headerWidget);
    header->addLayout(menuBar);

    QHBoxLayout* searchBar = new QHBoxLayout;
    searchBar->addWidget(m_albumName);
    searchBar->addWidget(m_search);

    header->addLayout(searchBar);

    QVBoxLayout* mainLyt = new QVBoxLayout(this);
    mainLyt->setSpacing(5);
    mainLyt->addWidget(headerWidget);
    mainLyt->setContentsMargins(0, 0, 0, 0);

    QVBoxLayout* exploreLayout = new QVBoxLayout(m_explorePage);

    QWidget* albums_widget = new QWidget(m_explorePage);
    albums_widget->setStyleSheet("background-color: #a091a3;");

    m_albumsLayout = new QGridLayout(albums_widget);
    m_albumsLayout->setAlignment(Qt::AlignTop);

    m_scrollArea->setWidget(albums_widget);
    m_scrollArea->setWidgetResizable(true);

    QList<Album> albums = m_db.getAlbums();

    QStringList albumNames;

    int i = 0;
    for (auto& album : albums) {
        albumNames << album.artist + " — " + album.name;

        AlbumCard* card = new AlbumCard(album, m_db);
        m_albumcards.append(card);

        QObject::connect(card, &AlbumCard::albumClicked, this, [this](const Album& selectedAlbum) {

                    AlbumDetailsPage* albumdetailspage = new AlbumDetailsPage(selectedAlbum, m_db);
                    albumdetailspage->changeCurrency(m_currency->currentText());

                    m_pages->addWidget(albumdetailspage);
                    m_pages->setCurrentWidget(albumdetailspage);
                    m_back->show();
                    m_albumName->hide();
                    m_search->hide();

                    QObject::connect(m_currency, &QComboBox::currentTextChanged,
                                     this, [albumdetailspage](const QString& currency) {
                                             albumdetailspage->changeCurrency(currency);
                                     });

                    QObject::connect(albumdetailspage, &AlbumDetailsPage::albumHearted,
                                     this, [this](const Album& album) {
                                         if (m_db.addFavorite(album.id)) {
                                             m_favoritePage->addFavorite(album);

                                             for (AlbumCard* card : std::as_const(m_albumcards)) {
                                                 if (card->getAlbum().id == album.id) {
                                                     card->setFavorite(true);
                                                     break;
                                                 }
                                             }
                                         }

                                     });
                    QObject::connect(albumdetailspage, &AlbumDetailsPage::albumUnhearted,
                                     this, [this](const Album& album) {
                                        if (m_db.removeFavorite(album.id)) {
                                            m_favoritePage->loadFavorites();

                                            for (AlbumCard* card : std::as_const(m_albumcards)) {
                                                if (card->getAlbum().id == album.id) {
                                                    card->setFavorite(false);
                                                    break;
                                                }
                                            }
                                        }
                                     });

                });

        QObject::connect(card, &AlbumCard::albumHearted,
                         this, [this, card](const Album& album) {
                             m_favoritePage->addFavorite(album);
                             m_favalbumcards.append(card);
                         });
        QObject::connect(card, &AlbumCard::albumUnhearted,
                         this, [this, card] {
                             m_favoritePage->loadFavorites();
                             m_favalbumcards.removeOne(card);
                         });

        int row = i / 4;
        int column = i % 4;

        m_albumsLayout->addWidget(card, row, column);

        i++;
    }

    // scroll area

    m_scrollArea->setWidget(albums_widget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    exploreLayout->addWidget(m_scrollArea);

    mainLyt->addWidget(m_pages);
    setLayout(mainLyt);
}

void SideB::connect()
{
    QObject::connect(m_back, &QToolButton::clicked, this, [this] {

        m_searchResultsPage->clearCards();

        displayAlbums(m_albumcards, m_albumsLayout);

        m_back->hide();
        m_pages->setCurrentWidget(m_explorePage);

        m_albumName->show();
        m_search->show();

        m_albumName->setDisabled(false);
        m_search->setDisabled(false);
    });

    QObject::connect(m_favorites, &QPushButton::clicked, this, [this]{
        showFavorites();
    });

    QObject::connect(m_favoritePage, &FavoritePage::closeFavoritePage, this, [this] {

        hideFavorites();
    });

    QObject::connect(m_currency, &QComboBox::currentTextChanged, this, [this](const QString& currency){
        for (AlbumCard* card : m_albumcards) {
            card->changeCurrency(currency);
        }

        m_favoritePage->changeCurrency(currency);
    });

    QObject::connect(m_about_sideb, &QPushButton::clicked, this, [this] {
        QMessageBox::about(this, "About SideB",
                           "<h2>About SideB</h2>"
                           "<p>More than just an album shop. "
                           "<p>SideB takes its name from <i>B-side</i> — "
                           "the other side of a record — and the idea of "
                           "being beside the music you love.</p>"
                           "<p>Explore albums, listen to music, build your wishlist, "
                           "keep track of albums you own, and bring your "
                           "most-wanted records home.</p>"
                           "<p><b>Stay close to the music. Stay SideB.</b></p>");
    });

    QObject::connect(m_search, &QPushButton::clicked,
                     this, [this] {
                         searchAlbums(m_albumName->text());
                     });

    QObject::connect(m_albumName->completer(),
                     QOverload<const QString&>::of(&QCompleter::activated),
                     this, [this](const QString& text) {
                         m_albumName->setText(text);
                         searchAlbums(text);
                     });

    QObject::connect(m_albumName, &QLineEdit::returnPressed,
                     m_search, &QPushButton::click);

    QShortcut* fullscreenShortcut = new QShortcut(QKeySequence::Find, this);

    QObject::connect(fullscreenShortcut, &QShortcut::activated, this, [this] {
                         if (isFullScreen()) {
                             showNormal();
                         }
                         else {
                             showFullScreen();
                         }
                     });

    QObject::connect(m_settings, &QPushButton::clicked, this, [this]{
                        m_pages->setCurrentWidget(m_settingsWindow);
                        m_back->show();

                        m_albumName->setDisabled(true);
                        m_search->setDisabled(true);
                    });

    QObject::connect(m_settingsWindow, &SettingsWindow::darkMode, this, [this](bool checked){
                setStyleSheet(checked ? Theme::dark : Theme::light);
    });
}

void SideB::showFavorites()
{
    m_pages->setEnabled(false);

    m_favoritePage->show();
    m_favoritePage->raise();

    QPropertyAnimation* animation = new QPropertyAnimation(m_favoritePage, "pos", this);

    animation->setDuration(300);
    animation->setStartValue(QPoint(width(), 0));
    animation->setEndValue(QPoint(width() - 500, 0));
    animation->setEasingCurve(QEasingCurve::OutCubic);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void SideB::hideFavorites()
{
    QPropertyAnimation* animation = new QPropertyAnimation(m_favoritePage, "pos", this);

    animation->setDuration(300);
    animation->setStartValue(m_favoritePage->pos());
    animation->setEndValue(QPoint(width(), 0));
    animation->setEasingCurve(QEasingCurve::OutCubic);

    QObject::connect(animation, &QPropertyAnimation::finished,
                     m_favoritePage, &QWidget::hide);

    m_pages->setEnabled(true);

    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void SideB::searchAlbums(const QString& text)
{
    QString searchText = text.trimmed();

    m_searchResultsPage->clearCards();

    for (AlbumCard* card : std::as_const(m_albumcards)) {
        m_albumsLayout->removeWidget(card);
    }

    displayAlbums(m_albumcards, m_albumsLayout);
    if (searchText.isEmpty()) {
        m_searchResultsPage->clearCards();
        m_pages->setCurrentWidget(m_explorePage);
        return;
    }


    QList<AlbumCard*> matchingCards;

    for (AlbumCard* card : std::as_const(m_albumcards)) {

        Album album = card->getAlbum();

        QString albumInfo = album.name + " — " + album.artist;

        if (albumInfo.contains(searchText, Qt::CaseInsensitive)) {
            matchingCards.append(card);
        }
    }

    m_searchResultsPage->displayCards(matchingCards);
    m_pages->setCurrentWidget(m_searchResultsPage);
}

void SideB::displayAlbums(const QList<AlbumCard*>& cards,
                          QGridLayout* layout)
{
    for (int i = 0; i < cards.size(); i++) {
        int row = i / 4;
        int column = i % 4;

        layout->addWidget(cards[i], row, column);
    }
}

void SideB::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    m_intro->setGeometry(rect());
    m_intro->raise();
}
