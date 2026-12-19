#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "Toolchain.h"
#include "BinaryWriter.h"
#include "IconWriter.h"
#include "ZipWriter.h"

/**
 * @struct Pack
 * @brief Packs one archive from the @c --pack command line.
 *
 * The extension of the archive selects the format. A @c zip archive goes
 * through ZipWriter. A @c dmg archive goes through a stage folder beside the
 * archive, a @c .DS_Store file written by BinaryWriter, and one @c hdiutil
 * process on macOS. On macOS, a dmg packs from a stage, and each staged bundle
 * gets its icon from IconWriter. Pack keeps no state.
 */
struct Pack
{
    /** Number of values in one row of the flat row array: item path, link name, link target. */
    static constexpr int tripleSize { 3 };
    /** Position of the link name in a row. */
    static constexpr int linkNameOffset { 1 };
    /** Position of the link target in a row. */
    static constexpr int linkTargetOffset { 2 };

    /**
     * @brief Packs the archive that the @c --pack command line names.
     *
     * The first positional path is the archive. The paths after it, with their
     * @c --link values, are the rows.
     *
     * @param arguments The command line.
     * @returns Ok, or the failure for a missing archive or item, an invalid
     *          @c --link or layout value, or the first failure of the pack.
     */
    static jam::Result toArchive (const jam::ArgumentList& arguments);

private:
    /** The number of leading positional paths a `--pack` invocation uses for the archive. */
    static constexpr int packArchiveCount { 1 };

    /**
     * @brief The `--link` flag word, without its `=\<name\>=\<target\>` value.
     * @returns The `--link` flag text.
     */
    static const jam::String& getLinkFlag();

    /**
     * @brief Answers whether every @c --link of @p arguments is well formed.
     *
     * A @c --link is well formed when it follows an item path, is the only
     * @c --link of that item, and has a non-empty name and a non-empty target
     * in its @c \<name\>=\<target\> value.
     *
     * @param arguments The parsed command-line arguments.
     * @returns @c true when every @c --link is well formed.
     */
    static bool isLinkValid (const jam::ArgumentList& arguments);

    /**
     * @brief Returns the rows of @p arguments, flat.
     *
     * Each path after the archive adds one row of Pack::tripleSize values: the
     * item path, the link name, and the link target. The link name and the link
     * target are empty when the item has no @c --link.
     *
     * @param arguments The parsed command-line arguments. Every @c --link is
     *                  well formed.
     * @returns The rows, flat.
     */
    static jam::Strings getPackRows (const jam::ArgumentList& arguments);

    /**
     * @brief Returns the @c --background flag text.
     *
     * @returns The flag that names the background image.
     */
    static const jam::String& getBackgroundFlag();

    /**
     * @brief Packs one archive.
     *
     * Fails when the extension of @p archive is not a known format, when an
     * item or the background image does not exist, or when two rows give the
     * archive root one name.
     *
     * @param arguments The command line, for the layout options and
     *                  @c --background.
     * @param archive   The archive to write. Its extension selects the format.
     * @param triples   The rows, flat: item path, link name, link target for
     *                  each row. The size is a multiple of tripleSize.
     * @returns Ok, or the failure with the path and the reason.
     */
    static jam::Result toArchive (const jam::ArgumentList& arguments, const jam::File& archive, const jam::Strings& triples);

    /**
     * @brief Returns the item files, in row order.
     *
     * @param triples The rows, flat.
     * @returns One file per row, resolved against the working directory.
     */
    static jam::Array<jam::File> getItems (const jam::Strings& triples);

    /**
     * @brief Returns the background image file.
     *
     * @param arguments The command line, with @c --background.
     * @returns The file, resolved against the working directory.
     */
    static jam::File getBackground (const jam::ArgumentList& arguments);

    /**
     * @brief Returns the link name of a row.
     *
     * @param triples The rows, flat.
     * @param row     The row index.
     * @returns The link name. It is empty when the row has no link.
     */
    static jam::String getLinkName (const jam::Strings& triples, int row);

    /**
     * @brief Returns the link target of a row.
     *
     * @param triples The rows, flat.
     * @param row     The row index.
     * @returns The link target text. It is empty when the row has no link.
     */
    static jam::String getLinkTarget (const jam::Strings& triples, int row);

    /**
     * @brief Answers whether a row has a link.
     *
     * @param triples The rows, flat.
     * @param row     The row index.
     * @returns True when the link name and the link target are not empty.
     */
    static bool hasLink (const jam::Strings& triples, int row);

    /**
     * @brief Answers whether each input file exists.
     *
     * @param arguments The command line. When it has @c --background, the
     *                  background image must exist as a file.
     * @param items     The item files.
     * @returns Ok, or the failure that names the first missing path.
     */
    static jam::Result isFound (const jam::ArgumentList& arguments, const jam::Array<jam::File>& items);

    /**
     * @brief Answers whether each name at the archive root is unique.
     *
     * The names are the item file names and the link names.
     *
     * @param archive The archive, named in the failure.
     * @param items   The item files.
     * @param triples The rows, flat.
     * @returns Ok, or the failure that names the first repeated name.
     */
    static jam::Result isUnique (const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples);

    /**
     * @brief Writes a zip archive through ZipWriter.
     *
     * Fails when the command line has a layout option or @c --background.
     * Those options apply to a @c dmg archive only.
     *
     * @param arguments The command line.
     * @param archive   The zip file to write.
     * @param items     The item files.
     * @param triples   The rows, flat. Each row with a link adds one
     *                  symbolic link entry.
     * @returns Ok, or the failure.
     */
    static jam::Result toZip (const jam::ArgumentList& arguments, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples);

    /**
     * @brief Writes a disk image.
     *
     * On macOS, the function creates a stage folder beside @p archive. The name
     * of the stage is the name of the archive without its extension, numbered
     * when that name is in use. The function clones each item into the stage
     * and writes the icon of each bundle. It then adds the links, the background
     * image and the @c .DS_Store file, and runs @c hdiutil on the stage. The
     * stage is deleted after @c hdiutil. On another host, it fails.
     *
     * @param arguments The command line, for the layout options and
     *                  @c --background.
     * @param archive   The disk image to write.
     * @param items     The item files.
     * @param triples   The rows, flat.
     * @returns Ok, or the failure. When the stage cannot be created, the
     *          failure names the stage. When the image step succeeds and the
     *          stage cannot be deleted, the failure names the stage.
     */
    static jam::Result toDmg (const jam::ArgumentList& arguments, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples);

   #if JAM_MAC
    /**
     * @brief Returns the @c hdiutil command line that creates a
     *        compressed image with the file system HFS+.
     *
     * The command line has @c -ov, @c -srcfolder, @c -volname,
     * @c -fs @c HFS+, and @c -format @c UDZO.
     *
     * @param stage       The folder that the image is built from.
     * @param archiveFile The disk image to create. Its name without
     *                    extension is the volume name.
     * @returns The argv, with @c hdiutil first.
     */
    static jam::Strings getImageArguments (const jam::File& stage, const jam::File& archiveFile);

    /**
     * @brief Fills the stage folder: the links, the background image, and
     *        the @c .DS_Store file.
     *
     * The items are already cloned into the stage.
     *
     * @param arguments The command line.
     * @param stage     The stage folder.
     * @param archive   The disk image. Its name without extension is the
     *                  volume name.
     * @param items     The item files.
     * @param triples   The rows, flat.
     * @returns Ok, or the first failure.
     */
    static jam::Result addStage (const jam::ArgumentList& arguments, const jam::File& stage, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples);

    /**
     * @brief Clones each item into the stage and writes its icon.
     *
     * @param items       The item files.
     * @param stagedItems The clone target of each item, in the order of
     *                    @p items.
     * @returns Ok, or the first failure.
     */
    static jam::Result addStageItems (const jam::Array<jam::File>& items, const jam::Array<jam::File>& stagedItems);

    /**
     * @brief Adds one symbolic link to the stage for each row that has a
     *        link.
     *
     * @param stage    The stage folder.
     * @param triples  The rows, flat.
     * @param rowCount The number of rows.
     * @returns Ok, or the failure that names the link that did not write.
     */
    static jam::Result addStageLinks (const jam::File& stage, const jam::Strings& triples, int rowCount);

    /**
     * @brief Returns the stage path of each item.
     *
     * @param stage The stage folder.
     * @param items The item files.
     * @returns One file per item, named like the item, in @p stage.
     */
    static jam::Array<jam::File> getStagedItems (const jam::File& stage, const jam::Array<jam::File>& items);

    /**
     * @brief Returns the file name of the background image in the stage.
     *
     * @param arguments The command line.
     * @returns The background prefix with the extension of the image. It is
     *          empty when the command line has no @c --background.
     */
    static jam::String getBackgroundName (const jam::ArgumentList& arguments);

    /**
     * @brief Clones the background image into the stage.
     *
     * The function does nothing when the command line has no
     * @c --background.
     *
     * @param arguments The command line.
     * @param stage     The stage folder.
     * @returns Ok, or the failure that names the path that did not write.
     */
    static jam::Result addStageBackground (const jam::ArgumentList& arguments, const jam::File& stage);

    /**
     * @brief Writes the @c .DS_Store file of the stage through BinaryWriter.
     *
     * @param arguments The command line, for the layout options.
     * @param stage     The stage folder.
     * @param archive   The disk image. Its name without extension is the
     *                  volume name.
     * @param items     The item files.
     * @param triples   The rows, flat.
     * @returns Ok, or the failure when the records do not fit or the file
     *          does not write.
     */
    static jam::Result addStageLayout (const jam::ArgumentList& arguments, const jam::File& stage, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples);
   #endif

    JAM_DECLARE_NON_COPYABLE (Pack)
};
