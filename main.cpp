#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include "splay-list.cpp"

#include <algorithm>
#include <deque>
#include <iostream>
#include <optional>
#include <set>


enum class RowKind
{
    Album,
    Track
};

struct UiRow
{
    RowKind kind;
    std::string albumName;
    Node* track = nullptr;
    sf::FloatRect bounds;
};

struct Layout
{
    std::vector<UiRow> rows;
    float height = 0.f;
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({960u, 600u}),
        "MP3 Player"
    );
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile(
            "NotoSans-VariableFont_wdth,wght.ttf"))
    {
        std::cerr << "Could not load font\n";
        return 1;
    }

    
    string musicLibrary = "../";
    fstream path_file("filepath.txt");
    getline(path_file, musicLibrary);
    if (!fs::exists(musicLibrary))
    {
        std::cerr << "Music directory not found: "
                  << musicLibrary << '\n';
        return 1;
    }

    Node* root = insertFiles(musicLibrary, nullptr);

    std::map<std::string, Album> albums;
    collectAlbums(root, albums);

    const float contentX = 250.f;
    const float contentWidth = 660.f;
    const float viewportTop = 20.f;
    const float viewportBottom = 510.f;
    const float viewportHeight = viewportBottom - viewportTop;
    const float albumHeight = 64.f;
    const float trackHeight = 34.f;
    const float nowPlayingTop = 510.f;

    float scrollOffset = 0.f;
    std::set<std::string> expandedAlbums;
    Node* selectedNode = nullptr;
    sf::Music music;

    //use splay tree or BST?
    bool splayStruct = true;

    std::deque<Node*> songQueue;
    bool playbackWasActive = false;

    auto enqueueRemaining = [&](const Album& album, Node* selected)
    {
        auto selectedIt =
            std::find(album.tracks.begin(), album.tracks.end(), selected);

        if (selectedIt == album.tracks.end())
            return;

        for (auto trackIt = selectedIt + 1;
            trackIt != album.tracks.end();
            ++trackIt)
        {
            if (*trackIt == nullptr)
                continue;

            if (std::find(songQueue.begin(), songQueue.end(), *trackIt)
                == songQueue.end())
            {
                songQueue.push_back(*trackIt);
            }
        }
    };

    auto buildLayout = [&]() {
        Layout layout;
        float y = viewportTop;

        for (const auto& [albumName, album] : albums)
        {
            layout.rows.push_back({
                RowKind::Album,
                albumName,
                nullptr,
                sf::FloatRect(
                    {contentX, y},
                    {contentWidth, albumHeight}
                )
            });
            y += albumHeight + 10.f;

            if (expandedAlbums.find(albumName) == expandedAlbums.end())
                continue;

            for (Node* track : album.tracks)
            {
                if (track == nullptr)
                    continue;

                layout.rows.push_back({
                    RowKind::Track,
                    albumName,
                    track,
                    sf::FloatRect(
                        {contentX + 24.f, y},
                        {contentWidth - 24.f, trackHeight}
                    )
                });
                y += trackHeight + 4.f;
            }
        }

        layout.height =
            std::max(0.f, y - viewportTop);
        return layout;
    };

    auto clampScroll = [&](float contentHeight) {
        const float maxOffset =
            std::max(0.f, contentHeight - viewportHeight);
        scrollOffset =
            std::clamp(scrollOffset, 0.f, maxOffset);
    };

    while (window.isOpen())
    {
        
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                continue;
            }

            if (const auto* wheel =
                    event->getIf<sf::Event::MouseWheelScrolled>())
            {
                if (wheel->wheel == sf::Mouse::Wheel::Vertical)
                {
                    const sf::Vector2f point =
                        window.mapPixelToCoords(wheel->position);

                    if (point.x >= contentX &&
                        point.x <= contentX + contentWidth &&
                        point.y >= viewportTop &&
                        point.y <= viewportBottom)
                    {
                        // Positive wheel delta scrolls content upward.
                        scrollOffset -= wheel->delta * 30.f;

                        Layout layout = buildLayout();
                        clampScroll(layout.height);
                    }
                }
            }

            const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>();

            if (mouse == nullptr ||
                mouse->button != sf::Mouse::Button::Left)
                continue;

            const sf::Vector2f point =
                window.mapPixelToCoords(mouse->position);

            Layout layout = buildLayout();

            for (UiRow row : layout.rows)
            {
                row.bounds.position.y -= scrollOffset;

                if (row.bounds.position.y < viewportTop ||
                    row.bounds.position.y + row.bounds.size.y >
                        viewportBottom)
                    continue;

                if (!row.bounds.contains(point))
                    continue;

                if (row.kind == RowKind::Album)
                {
                    if (expandedAlbums.find(row.albumName) != expandedAlbums.end()){
                        expandedAlbums.erase(row.albumName);
                    }
                    else{
                        expandedAlbums.insert(row.albumName);
                    }
                    Layout updatedLayout = buildLayout();
                    clampScroll(updatedLayout.height);
                }
                else if (row.track != nullptr)
                {
                    auto albumIt = albums.find(row.albumName);
                    if (albumIt != albums.end()){
                        songQueue.clear();
                        enqueueRemaining(albumIt->second, row.track);
                    }
                    
                    music.stop();

                    selectedNode = row.track;
                    //performChecks(root, albums, true, 5);
                    root = play(root, row.track->name, music, splayStruct);
                    playbackWasActive = true;
                    
                }

                break;
            }
        }

        Layout layout = buildLayout();
        clampScroll(layout.height);

        window.clear(sf::Color(18, 20, 28));

        sf::RectangleShape sidebar({220.f, 600.f});
        sidebar.setFillColor(sf::Color(28, 31, 43));
        window.draw(sidebar);

        sf::Text heading(font);
        heading.setString("Queue");
        heading.setCharacterSize(26);
        heading.setFillColor(sf::Color::White);
        heading.setPosition({24.f, 20.f});
        window.draw(heading);

        sf::Text queueHeading(font);
        queueHeading.setString("Queue");
        queueHeading.setCharacterSize(20);
        queueHeading.setFillColor(sf::Color::White);
        queueHeading.setPosition({20.f, 70.f});
        window.draw(queueHeading);

        float queueY = 105.f;

        for (Node* queuedTrack : songQueue)
        {
            if (queuedTrack == nullptr)
                continue;

            sf::Text queuedTitle(font);
            queuedTitle.setString(queuedTrack->name);
            queuedTitle.setCharacterSize(13);
            queuedTitle.setFillColor(sf::Color(200, 200, 210));
            queuedTitle.setPosition({20.f, queueY});
            window.draw(queuedTitle);

            queueY += 24.f;

            if (queueY > nowPlayingTop - 24.f)
                break;
        }

        for (UiRow row : layout.rows)
        {
            row.bounds.position.y -= scrollOffset;

            const float rowBottom =
                row.bounds.position.y + row.bounds.size.y;

            if (rowBottom <= viewportTop ||
                row.bounds.position.y >= nowPlayingTop)
                continue;

            if (row.kind == RowKind::Album)
            {
                sf::RectangleShape card(
                    sf::Vector2f(row.bounds.size)
                );
                card.setPosition(row.bounds.position);
                card.setFillColor(sf::Color(48, 52, 70));
                window.draw(card);

                sf::Text label(font);
                const bool expanded =
                    expandedAlbums.find(row.albumName) != expandedAlbums.end();

                label.setString(
                    (expanded ? "[-] " : "[+] ") +
                    row.albumName);
                label.setCharacterSize(20);
                label.setFillColor(sf::Color::White);
                label.setPosition({
                    row.bounds.position.x + 16.f,
                    row.bounds.position.y + 18.f
                });
                window.draw(label);
            }
            else
            {
                sf::RectangleShape trackRow(
                    sf::Vector2f(row.bounds.size)
                );
                trackRow.setPosition(row.bounds.position);
                trackRow.setFillColor(
                    row.track == selectedNode
                        ? sf::Color(65, 75, 105)
                        : sf::Color(38, 41, 56)
                );
                window.draw(trackRow);

                sf::Text title(font);
                title.setString(row.track->name);
                title.setCharacterSize(16);
                title.setFillColor(sf::Color::White);
                title.setPosition({
                    row.bounds.position.x + 12.f,
                    row.bounds.position.y + 7.f
                });
                window.draw(title);
            }
        }

        sf::RectangleShape nowPlayingBar({960.f, 90.f});
        nowPlayingBar.setPosition({0.f, nowPlayingTop});
        nowPlayingBar.setFillColor(sf::Color(28, 31, 43));
        window.draw(nowPlayingBar);

        sf::Text nowPlayingText(font);
        nowPlayingText.setCharacterSize(18);
        nowPlayingText.setFillColor(sf::Color::White);
        nowPlayingText.setPosition({20.f, 535.f});
        nowPlayingText.setString(
            selectedNode == nullptr
                ? "Nothing playing"
                : "Now playing: " + selectedNode->name
        );
        window.draw(nowPlayingText);

        if (playbackWasActive &&
            music.getStatus() == sf::SoundSource::Status::Stopped)
        {
            playbackWasActive = false;

            if (!songQueue.empty())
            {
                Node* nextTrack = songQueue.front();
                songQueue.pop_front();

                selectedNode = nextTrack;
                root = play(root, selectedNode->name, music, splayStruct);
                playbackWasActive = true;
                
            }
        }

        window.display();
    }

    destructAll(root);
    return 0;
}
