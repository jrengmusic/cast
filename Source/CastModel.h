/**
 * @file CastModel.h
 * @brief Application `jam::Model` owning CAST TUI parameters, console subtree, and `~/.config/cast/` overlays.
 */

#pragma once
#include <JuceHeader.h>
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

    /** @brief Constructs the model, registers `parameters.md` fields, and seeds the `console` subtree. */
    CastModel();

    /** @brief Default destructor. */
    ~CastModel() override = default;

    /**
     * @brief Resolves a file inside `~/.config/cast/` (or returns the directory itself when @p fileName is empty).
     * @param fileName  Relative filename under `~/.config/cast/`, or empty for the directory.
     * @return Resolved `juce::File`.
     */
    static juce::File getConfigFile (const juce::String& fileName);

    /** @brief Loads and validates `~/.config/cast/settings.md` and `theme.md`, overlaying them onto defaults. */
    void loadFromPath();

private:
    static juce::ValueTree getConfigTable (const jam::ConfigDocument& document, const juce::Identifier& tableId);
    static juce::ValueTree getKeysTree (const jam::ConfigDocument& document);
    static juce::ValueTree getDefaultStyleTree();
    static juce::ValueTree getStyleTree (const jam::ConfigDocument& document);
    static const juce::String& getOrCreateDefaultThemeText();
    static juce::ValueTree getOrCreateConfigTree (const juce::File& file,
                                                  const jam::ConfigDocument& defaultDocument,
                                                  const std::function<juce::String()>& getDefaultText,
                                                  const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                  juce::ValueTree defaultTree);
    void setChild (juce::ValueTree child);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastModel)
};
