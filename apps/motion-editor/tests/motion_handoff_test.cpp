// Motion handoff consumer: a Video Editor request opens a linked composition, and Motion Studio
// publishes the saved revision to the render the Video Editor watches. Covers the pending
// publication marker, propagation of Image Editor publications, and the rule that unsaved
// edits are never published.

#include "ui/main_window/main_window.h"
#include "model/composition_document.h"
#include "model/motion_project_data.h"
#include "persistence/motion_document_store.h"

#include <creative_suite/media/media_library.h>
#include <creative_suite/media/video_playback.h>
#include <creative_suite/motion_handoff/request.h>

#include <QAction>
#include <QApplication>
#include <QColor>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QImage>
#include <QJsonDocument>
#include <QSaveFile>
#include <QSettings>
#include <QTemporaryDir>
#include <QThread>

#include <cstdlib>
#include <filesystem>
#include <functional>
#include <iostream>
#include <optional>

namespace {

using motion::ui::MainWindow;

void require(bool condition, const char* message)
{
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

bool waitFor(const std::function<bool()>& condition, int timeout_ms = 60000)
{
    QElapsedTimer timer;
    timer.start();
    while (!condition() && timer.elapsed() < timeout_ms) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 25);
        QThread::msleep(5);
    }
    QCoreApplication::processEvents(QEventLoop::AllEvents, 25);
    return condition();
}

void settle(int milliseconds)
{
    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < milliseconds) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 25);
        QThread::msleep(5);
    }
}

std::filesystem::path pathFromQString(const QString& value)
{
    const auto bytes = value.toUtf8();
    const auto* begin = reinterpret_cast<const char8_t*>(bytes.constData());
    return std::filesystem::path(std::u8string(begin, begin + bytes.size()));
}

QString pathToQString(const std::filesystem::path& path)
{
    const auto encoded = path.generic_u8string();
    return QString::fromUtf8(reinterpret_cast<const char*>(encoded.data()),
                             static_cast<qsizetype>(encoded.size()));
}

void writeImage(const std::filesystem::path& path, const QColor& color, int width, int height)
{
    QImage image(width, height, QImage::Format_ARGB32);
    image.fill(color);
    QSaveFile file(pathToQString(path));
    require(file.open(QIODevice::WriteOnly) && image.save(&file, "PNG") && file.commit(),
            "a linked image fixture is written atomically");
}

QAction* action(MainWindow& window, const char* name)
{
    auto* found = window.findChild<QAction*>(QString::fromLatin1(name));
    require(found != nullptr, name);
    return found;
}

// Center pixel of the first frame of the published render, if it can be decoded.
std::optional<QColor> renderCenter(const std::filesystem::path& render)
{
    try {
        auto session = creative_suite::media::VideoPlaybackSession::open(render);
        const auto frame = session->decode_next_frame();
        if (!frame.has_value() || *frame == nullptr) return std::nullopt;
        const auto& pixels = **frame;
        const auto offset = static_cast<std::size_t>(pixels.height / 2) *
                static_cast<std::size_t>(pixels.stride) +
            static_cast<std::size_t>(pixels.width / 2) * 4U;
        if (offset + 2 >= pixels.rgba_pixels.size()) return std::nullopt;
        return QColor(pixels.rgba_pixels[offset], pixels.rgba_pixels[offset + 1],
                      pixels.rgba_pixels[offset + 2]);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

bool near(const std::optional<QColor>& actual, const QColor& expected, int tolerance = 6)
{
    return actual.has_value() && std::abs(actual->red() - expected.red()) <= tolerance &&
        std::abs(actual->green() - expected.green()) <= tolerance &&
        std::abs(actual->blue() - expected.blue()) <= tolerance;
}

std::optional<std::filesystem::file_time_type> modifiedTime(const std::filesystem::path& path)
{
    std::error_code error;
    const auto time = std::filesystem::last_write_time(path, error);
    if (error) return std::nullopt;
    return time;
}

bool fileExists(const std::filesystem::path& path)
{
    std::error_code error;
    return std::filesystem::exists(path, error) && !error;
}

} // namespace

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QCoreApplication::setOrganizationName(QStringLiteral("Creative Suite Motion Tests"));
    QCoreApplication::setApplicationName(QStringLiteral("Motion Studio Handoff Tests"));
    QTemporaryDir settings_directory;
    require(settings_directory.isValid(), "temporary settings directory is available");
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings_directory.path());
    QSettings::setPath(QSettings::IniFormat, QSettings::SystemScope, settings_directory.path());

    QTemporaryDir temporary;
    require(temporary.isValid(), "temporary handoff directory is available");
    const auto root = pathFromQString(temporary.path());
    constexpr int width = 64;
    constexpr int height = 48;
    const QColor purple(90, 35, 170);
    const QColor green(30, 200, 60);
    const QColor rectangle_fill(255, 183, 54);

    // A saved linked composition: one image layer whose Image Editor sidecar publishes a PNG.
    const auto source_path = root / "source.png";
    writeImage(source_path, purple, width, height);
    const auto link_directory = root / "composition.motion.motion-studio" / "image-editor" / "1-link";
    std::filesystem::create_directories(link_directory);
    using creative_suite::media::MediaLibrary;
    const motion::model::LinkedImageDocument link{
        MediaLibrary::canonicalPath(link_directory / "composition.cimg"),
        MediaLibrary::canonicalPath(link_directory / "published.png"),
        MediaLibrary::canonicalPath(link_directory / "source.png")};
    writeImage(link.source_snapshot_path, purple, width, height);
    writeImage(link.published_output_path, purple, width, height);

    motion::model::CompositionDocument fixture(width, height, {30, 1}, {});
    creative_suite::media::VideoMetadata metadata;
    metadata.kind = creative_suite::media::MediaKind::Image;
    metadata.source_path = MediaLibrary::canonicalPath(source_path);
    metadata.display_name = "Source";
    motion::model::LayerId layer_id = 0;
    require(fixture.addMediaLayer(metadata, 0, &layer_id) ==
                    motion::model::AddMediaLayerResult::Added &&
                fixture.setLayerLinkedImage(layer_id, link),
            "the fixture composition has a linked image layer");
    motion::model::MotionProjectData saved;
    saved.composition = {{width, height}, {30, 1}};
    saved.layers = fixture.layers();
    saved.media.push_back({MediaLibrary::canonicalPath(source_path),
                           creative_suite::media::MediaKind::Image, "Source", "Unsorted"});
    const auto document_path = root / "composition.motion";
    motion::persistence::MotionDocumentStore::save(document_path, saved);

    // The Video Editor's handoff request. The render is absent and a pending-publication marker
    // remains, as after a publication that failed or was interrupted by closing Motion Studio.
    const auto render = root / "render.mkv";
    auto marker = render;
    marker += ".pending";
    {
        QFile pending(pathToQString(marker));
        require(pending.open(QIODevice::WriteOnly) && pending.write("1\n") == 2,
                "the pending-publication marker fixture is written");
    }
    creative_suite::motion_handoff::Request request;
    request.origin_kind = QStringLiteral("media_item");
    request.source_kind = QStringLiteral("image");
    request.source_path = pathToQString(source_path);
    request.document_path = pathToQString(document_path);
    request.published_output_path = pathToQString(render);
    request.container = QStringLiteral("matroska");
    request.codec = QStringLiteral("ffv1");
    request.quality = QStringLiteral("high");
    request.canvas_width = width;
    request.canvas_height = height;
    const auto request_path = root / "handoff.json";
    {
        QFile file(pathToQString(request_path));
        require(file.open(QIODevice::WriteOnly) &&
                    file.write(QJsonDocument(request.toJson()).toJson()) > 0,
                "the handoff request is written");
    }

    {
        MainWindow window(nullptr, root / "recovery", "handoff-tests");
        window.show();
        window.openHandoffRequest(request_path);
        require(waitFor([&] {
            return window.compositionDocument() != nullptr &&
                window.compositionDocument()->layers().size() == 1;
        }), "the handoff opens the existing linked composition");

        // S5: reopening resumes the pending publication and clears the marker on success.
        require(waitFor([&] { return fileExists(render) && !fileExists(marker); }),
                "a pending publication is resumed when the linked composition reopens");
        require(near(renderCenter(render), purple),
                "the resumed publication renders the saved composition");

        // S3: an Image Editor publication propagates to the Video Editor's render.
        auto previous = modifiedTime(render);
        writeImage(link.published_output_path, green, width, height);
        require(waitFor([&] {
            return modifiedTime(render) != previous && !fileExists(marker) &&
                near(renderCenter(render), green);
        }), "a changed linked image republishes the Motion render");

        // S4: unsaved edits are never published, even by an explicit export.
        action(window, "motion-new-rectangle-layer-action")->trigger();
        require(window.isWindowModified() && window.compositionDocument()->layers().size() == 2,
                "a rectangle layer is an unsaved edit");
        previous = modifiedTime(render);
        action(window, "motion-export-video-action")->trigger();
        require(waitFor([&] {
            return modifiedTime(render) != previous && !fileExists(marker) &&
                renderCenter(render).has_value();
        }), "Export Video in a linked composition republishes the render");
        require(near(renderCenter(render), green) && window.isWindowModified(),
                "a linked publication contains only the last saved revision");

        // Saving publishes the new revision.
        previous = modifiedTime(render);
        action(window, "motion-save-composition-action")->trigger();
        require(!window.isWindowModified(), "Save clears the dirty state");
        require(waitFor([&] {
            return modifiedTime(render) != previous && !fileExists(marker) &&
                near(renderCenter(render), rectangle_fill);
        }), "Save publishes the saved revision with the new layer");
        window.close();
    }

    {
        // An up-to-date render is not republished when the composition reopens.
        const auto before = modifiedTime(render);
        MainWindow window(nullptr, root / "recovery", "handoff-tests-reopen");
        window.show();
        window.openHandoffRequest(request_path);
        require(waitFor([&] {
            return window.compositionDocument() != nullptr &&
                window.compositionDocument()->layers().size() == 2;
        }), "the saved composition reopens from the handoff");
        settle(2000);
        require(modifiedTime(render) == before && !fileExists(marker),
                "an up-to-date render is left unchanged on reopen");
        window.close();
    }

    std::cout << "Motion handoff tests passed\n";
    return EXIT_SUCCESS;
}
