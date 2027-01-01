/*******************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
********************************************************************************/

/**
 * @file Files.h
 * @brief CAST's own file and directory names, referenced by the engine.
 */

#pragma once

namespace files
{
/*_____________________________________________________________________________*/

/** @brief File and directory names CAST reads and writes: manifest, help, banner, style files, stdin name, sync info. */

extern const jam::Identifier castDirectory;      ///< Sync style directory under a target root.
extern const jam::Identifier castFormat;         ///< Style file name, searched first.
extern const jam::Identifier castFormatAlternate;///< Style file name, searched second.
extern const jam::Identifier castHelp;           ///< Rendered help text.
extern const jam::Identifier castOutput;         ///< Banner artwork source.
extern const jam::Identifier configDirectory;    ///< Folder under the home folder that holds the settings.
extern const jam::Identifier standardInput;      ///< Stdin file name in a diagnostic.
extern const jam::Identifier parameters;         ///< TUI model parameter schema file name.
extern const jam::Identifier settings;           ///< TUI keybinding config file name.
extern const jam::Identifier modulesInfo;        ///< Sync root info file name.
extern const jam::Identifier castTools;          ///< MCP tool manifest resource file name.

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
