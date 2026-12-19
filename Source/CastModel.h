/**
 * @file CastModel.h
 * @brief Application `jam::Model` owning CAST TUI parameters, console subtree, and `~/.config/cast/` overlays.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @class CastModel
 * @brief Single source of truth for CAST TUI state (`projectName`, `status`, `footer`,
 *        `isRunning`, `exitCode`, `warningCount`, `errorCount`, `progress`, and `console` subtree)
 *        and user key/theme configuration loaded from `~/.config/cast/`.
 */
class CastModel : public jam::Model
{
public:
    /** @brief Returns the shared `CastModel` singleton instance. */
    static CastModel* getInstance() noexcept;

    /** @brief Constructs the model, registers `parameters.md` fields, and initializes the `console` subtree. */
    CastModel();

    /** @brief Default destructor. */
    ~CastModel() = default;

    /**
     * @brief Resolves a file inside `~/.config/cast/` (or returns the directory itself when @p fileName is empty).
     * @param fileName  Relative filename under `~/.config/cast/`, or empty for the directory.
     * @return Resolved `jam::File`.
     */
    static jam::File getConfigFile (const jam::String& fileName);

    /** @brief Loads and validates `~/.config/cast/settings.md` and `theme.md`, overlaying them onto defaults. */
    void loadFromPath();

private:
    /**
     * @brief Removes the table @p tableId from the `config` tree of @p document and returns it.
     * @param document  Configuration document.
     * @param tableId   Table to take.
     * @return The table, or an invalid tree when @p document has no such table.
     */
    static jam::Properties getConfigTable (const jam::ConfigDocument& document, const jam::Identifier& tableId);

    /**
     * @brief Builds the `config` tree of @p document: the editor default keys, the quit, rerun and cancel keys, and the preferences.
     *
     * A key or preference absent from @p document takes its value from the embedded `settings.md`.
     * @param document  Settings document.
     * @return `config` tree with `keys` and `preferences`.
     */
    static jam::Properties getUserTree (const jam::ConfigDocument& document);

    /** @brief Returns the style tree of the embedded stylesheet. */
    static jam::Properties getDefaultStyleTree();

    /**
     * @brief Returns the default style tree with the values and children of @p document laid over it.
     * @param document  Theme document.
     * @return Merged style tree.
     */
    static jam::Properties getStyleTree (const jam::ConfigDocument& document);

    /** @brief Returns the default `theme.md` text: the embedded theme header and the embedded stylesheet as Markdown; built once. */
    static const jam::String& getOrCreateDefaultThemeText();

    /**
     * @brief Returns the tree of @p file, and writes @p file from @p getDefaultText when it does not exist.
     * @param file             Configuration file.
     * @param defaultDocument  Document whose rules validate @p file.
     * @param getDefaultText   Returns the text of a new @p file.
     * @param getTree          Builds the tree from the file document.
     * @param defaultTree      Tree returned when @p file is absent or invalid.
     * @return Tree of @p file, or @p defaultTree.
     */
    static jam::Properties getOrCreateConfigTree (const jam::File& file,
                                                  const jam::ConfigDocument& defaultDocument,
                                                  const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::String()>& getDefaultText,
                                                  const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Properties (const jam::ConfigDocument&)>& getTree,
                                                  jam::Properties defaultTree);

    /**
     * @brief Replaces the child of the model properties that has the type of @p child.
     * @param child  New child tree.
     */
    void setChild (jam::Properties child);

    JAM_DECLARE_NON_COPYABLE (CastModel)
};
