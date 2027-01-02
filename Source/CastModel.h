/**
 * @file CastModel.h
 * @brief Application `jam::Model` owning CAST TUI run state, console parameters, and `~/.config/cast/` overlays.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @class CastModel
 * @brief Single source of truth for interactive CAST TUI run parameters, console state, keybindings, and theme styles.
 *
 * Bridges worker-thread and PTY parameter updates (`projectName`, `status`, `footer`, `isRunning`,
 * `exitCode`, `warningCount`, `errorCount`, `progress`, `closeWhenFinished`, and `console` shell
 * state) to message-thread `jam::Properties` listeners on `CastAppProcessor` and `CastView`. Also
 * manages `~/.config/cast/settings.md` and `theme.md`, materializing default files on first launch
 * and validating user edits against embedded `BinaryData` schemas so malformed user tables fall
 * back cleanly to embedded defaults.
 *
 * Owned through `jam::SharedInstance<CastModel>` inside `CastAppProcessor`. Never instantiate
 * `CastModel` in headless CLI or `ToolServer` runs; headless codegen uses `Model` (`Source/Model.h`).
 *
 * @code{.cpp}
 * jam::SharedInstance<CastModel> model { std::in_place };
 * model->loadFromPath();
 * model->setValue (jam::Identifier::toType (Id::cast), Id::projectName, "cast");
 * @endcode
 *
 * @see CastAppProcessor, CastView, Model
 */
class CastModel : public jam::Model
{
public:
    /**
     * @brief Accesses the active `jam::SharedInstance<CastModel>` singleton when a TUI session is alive.
     *
     * @return Pointer to the live `CastModel` instance, or `nullptr` when no `SharedInstance<CastModel>` exists.
     */
    static CastModel* getInstance() noexcept;

    /** @brief Registers all `parameters.md` fields and `console` PTY slots on a fresh `Id::cast` root model. */
    CastModel();

    /** @brief Default destructor; `jam::Model` detaches its internal listeners automatically. */
    ~CastModel() = default;

    /**
     * @brief Resolves `~/.config/cast/<fileName>` (or `~/.config/cast` itself when @p fileName is empty).
     *
     * @param fileName Relative config filename such as `settings.md` or `theme.md`, or empty for the directory.
     * @return Resolved `jam::File` inside the user configuration directory.
     */
    static jam::File getConfigFile (const jam::String& fileName);

    /**
     * @brief Loads, creates if absent, validates, and overlays `~/.config/cast/settings.md` and `theme.md`.
     *
     * Replaces the `keys` and `style` subtrees on `getProperties()` and updates the
     * `closeWhenFinished` parameter slot on the message thread.
     */
    void loadFromPath();

private:
    /**
     * @brief Extracts and detaches one named table subtree from the `config` properties of @p document.
     *
     * @param document Parsed configuration Markdown document.
     * @param tableId  Table identifier (`Id::keys` or `Id::preferences`) to extract.
     * @return Detached `jam::Properties` subtree for @p tableId, or an invalid tree if absent.
     */
    static jam::Properties getConfigTable (const jam::ConfigDocument& document, const jam::Identifier& tableId);

    /**
     * @brief Builds the merged user `config` tree combining `jam::TextEditor` defaults, command keys, and preferences.
     *
     * Any keybinding or preference omitted from @p document inherits its value from the embedded `settings.md`.
     *
     * @param document Validated user or default settings document.
     * @return Complete `config` tree containing `keys` and `preferences` children.
     */
    static jam::Properties getUserTree (const jam::ConfigDocument& document);

    /**
     * @brief Parses the embedded `Source/style.css` resource into the baseline style `Properties` tree.
     *
     * @return Fresh `jam::Properties` style tree holding every default colour and layout metric.
     */
    static jam::Properties getDefaultStyleTree();

    /**
     * @brief Overlays user theme properties and child selectors from @p document onto `getDefaultStyleTree()`.
     *
     * @param document Validated `theme.md` configuration document.
     * @return Merged style `jam::Properties` tree ready for `jam::StyleSheet`.
     */
    static jam::Properties getStyleTree (const jam::ConfigDocument& document);

    /**
     * @brief Synthesizes and caches the default `theme.md` text from the embedded theme header and `style.css`.
     *
     * @return Reference to the cached default `theme.md` Markdown string.
     */
    static const jam::String& getOrCreateDefaultThemeText();

    /**
     * @brief Loads @p file (writing @p getDefaultText when absent), validates it against @p defaultDocument, and builds its tree.
     *
     * @param file            Target configuration file on disk.
     * @param defaultDocument Embedded reference document defining the validation rules and table schemas.
     * @param getDefaultText  Callback producing initial file contents when @p file does not yet exist.
     * @param getTree         Callback converting the validated `ConfigDocument` into a `jam::Properties` tree.
     * @param defaultTree     Fallback `jam::Properties` tree returned when @p file fails to open or fails validation.
     * @return Validated user `jam::Properties` tree, or @p defaultTree on missing or invalid disk input.
     */
    static jam::Properties getOrCreateConfigTree (const jam::File& file,
                                                  const jam::ConfigDocument& defaultDocument,
                                                  const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::String()>& getDefaultText,
                                                  const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Properties (const jam::ConfigDocument&)>& getTree,
                                                  jam::Properties defaultTree);

    /**
     * @brief Replaces the existing direct child of `getProperties()` matching `child.getType()` with @p child.
     *
     * @param child Complete replacement subtree (`keys` or `style`) to attach at root level.
     */
    void setChild (jam::Properties child);

    JAM_DECLARE_NON_COPYABLE (CastModel)
};
