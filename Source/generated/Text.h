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
 * @file Text.h
 * @brief Engine message strings — one constant per fatal, one for success.
 */

#pragma once

namespace text
{
/*_____________________________________________________________________________*/

/**
 * @brief Engine message texts, emitted verbatim when a gate fails or a run completes.
 *
 * Each constant is the exact text CAST prints for one fatal in SPEC §10.1, plus the
 * one success line printed when every step of a run succeeds. The Validator and
 * main.cpp own the decision; these strings are the words they speak. Prefix/affix-
 * shaped entries pair with the offender's own text.
 */
struct Diagnostics
{
    static constexpr const char* const failNotFound           { "not found"                                                                                                  };///< Referenced table, column, symbol, or file does not exist.
    static constexpr const char* const failUnknownTransform   { "unknown transform"                                                                                          };///< A format cell named an operation outside §8.
    static constexpr const char* const failTemplateMissing    { "template not found"                                                                                         };///< A shape address named a fence that does not exist in its template file.
    static constexpr const char* const failStructureMissing   { "structure not declared"                                                                                     };///< An output row declares no structure column entry.
    static constexpr const char* const failOrphan             { "orphan template"                                                                                            };///< A list or description line with no partner at its own depth and ordinal.
    static constexpr const char* const failTableMissing       { "table not found"                                                                                            };///< An address named a table that does not exist.
    static constexpr const char* const failOutputMissing      { "output not found"                                                                                           };///< An index symbol names a file that does not exist.
    static constexpr const char* const failColumnUnknown      { "column not in the matched table"                                                                            };///< A named token matched no column of the addressed table.
    static constexpr const char* const failDuplicate          { "duplicate \""                                                                                               };///< Prefix — a column entry repeated byte-exactly.
    static constexpr const char* const failFormatAdjacent     { "format column has no column to format"                                                                      };///< | format | format | adjacency.
    static constexpr const char* const failAmbiguous          { "nested shape has more than one candidate"                                                                   };///< A shape's arity does not match the sources supplied.
    static constexpr const char* const failOutputWrite        { "cannot write output"                                                                                        };///< An output file could not be written.
    static constexpr const char* const failBindingDuplicate   { "duplicate binding"                                                                                          };///< A shape declared one binding name twice.
    static constexpr const char* const failMarkerUnterminated { "unterminated marker"                                                                                        };///< A ::: marker in a shape block never closed.
    static constexpr const char* const failMapOrphan          { "map line has no shape paragraph"                                                                            };///< A list line paired with no structure line and no shape paragraph at its depth.
    static constexpr const char* const failToolchain          { "toolchain command failed"                                                                                   };///< A toolchain row's process could not start or exited nonzero.
    static constexpr const char* const failToolchainArgument  { "toolchain argument not declared"                                                                            };///< A --\<word\> CLI argument matched no toolchain row's argument column.
    static constexpr const char* const failToolchainColumn    { "toolchain column not declared"                                                                              };///< A ## toolchain table's header row declares no command or flag column.
    static constexpr const char* const failArchiveExtension   { "unknown archive extension"                                                                                  };///< A --pack archive extension is neither .zip nor .dmg.
    static constexpr const char* const failArchiveHost        { "dmg archive needs the mac host"                                                                             };///< A .dmg archive on a host other than mac.
    static constexpr const char* const failPackArguments      { "--pack takes one archive, one or more items, and one complete --link=<name>=<target> at most for each item" };///< A --pack line with no archive, with no item, or with a --link that is not after an item, is a second --link on one item, or is not \<name\>=\<target\>.
    static constexpr const char* const failPackOption         { "layout and background options need a .dmg archive"                                                          };///< A --pack layout option or --background with a .zip archive.
    static constexpr const char* const failBinaryArguments    { "--binary takes one output directory and one or more input files"                                            };///< A --binary line with no output directory or no input file.
    static constexpr const char* const failFencePrefix        { "unknown fence prefix"                                                                                       };///< A fence's bracket word is not a comment-syntax extension or no-banner.
    static constexpr const char* const failReservedName       { "unknown reserved name"                                                                                      };///< A bracketed marker or bullet name outside the reserved set.
    static constexpr const char* const failRegionFile         { "region file not found"                                                                                      };///< A region row's file does not exist.
    static constexpr const char* const failRegionPair         { "[begin] and [end] must be declared together"                                                                };///< A region row declared one delimiter binding without the other.
    static constexpr const char* const failRegionDelimiter    { "region delimiter not found or out of order"                                                                 };///< A region delimiter matched no line, or [end] matched at or before [begin].
    static constexpr const char* const failRegionShared       { "file shared between region and whole-file rows"                                                             };///< A file was declared by both a region row and a whole-file row.
    static constexpr const char* const failRegionOverlap      { "regions overlap in one file"                                                                                };///< Two regions of one file overlap.
    static constexpr const char* const failSyncInfo           { "user-modules-info.md not found"                                                                             };///< A sync root carries no user-modules-info.md file.
    static constexpr const char* const failSyncIdentity       { "composed identity key missing"                                                                              };///< A composed identity key is absent from either sync file.
    static constexpr const char* const failSyncModule         { "kernel module directory missing or undeclared"                                                              };///< A kernel row named no directory, or a filePrefix directory was undeclared.
    static constexpr const char* const failSyncCorrespondence { "kernel sets do not correspond"                                                                              };///< The two sync files' kernel sets do not correspond one to one.
    static constexpr const char* const failSyncSubmodule      { "submodule file missing or unlisted"                                                                         };///< A kernel directory file had no submodule row, or a submodule row named no file.
    static constexpr const char* const failSyncContamination  { "target token present in source"                                                                             };///< A source text file already contained a pair's target value.
    static constexpr const char* const failSyncRoot           { "source and target roots are the same"                                                                       };///< The sync source root and target root resolved to the same directory.
    static constexpr const char* const failSyncRead           { "source file cannot be read"                                                                                 };///< A sync source file could not be read.
    static constexpr const char* const failSyncArguments      { "--sync takes a source root and a target root"                                                               };///< A --sync line did not carry exactly two roots.
    static constexpr const char* const failFlagValue          { "flag value out of range"                                                                                    };///< A --line-wrap value below 1, or a --line-wrap or --pack layout value that is not an integer.
    static constexpr const char* const failFormatColumn       { "format column not declared"                                                                                 };///< A style-file ## format table's header row declares no name or width column.
    static constexpr const char* const failFormatWidth        { "format width must be a fraction in (0, 1] or a positive integer for line-wrap"                              };///< A format width cell or frontmatter format value is outside its valid range.
    static constexpr const char* const failInPlaceInput       { "cannot use -i when reading from stdin"                                                                      };///< A --format line with -i that reads stdin.
    static constexpr const char* const failFlagUnknown        { "unknown flag"                                                                                               };///< A dash argument on a --format or --tables line that is not a flag word of that line.
    static constexpr const char* const failStandardInput      { "standard input cannot be read"                                                                              };///< Stdin could not be read.
    static constexpr const char* const done                   { "Fine."                                                                                                      };///< Every step of the run succeeded.
    static constexpr const char* const consolePromptPrefix    { "   "                                                                                                        };///< Echoed toolchain command prefix.
    static constexpr const char* const consoleSuccessPrefix   { "\xe2\x9c\x93"                                                                                               };///< Toolchain success summary prefix.
    static constexpr const char* const consoleFailurePrefix   { "\xe2\x9c\x97"                                                                                               };///< Toolchain failure summary prefix.
    static constexpr const char* const consoleDone            { "\xe2\x9c\x93 Done"                                                                                          };///< Console line when toolchain succeeds with warnings.
    static constexpr const char* const consoleFailed          { "\xe2\x9c\x97 Failed (exit %s)"                                                                              };///< Console line when toolchain exits non-zero.
    static constexpr const char* const consoleAborted         { "\xe2\x9c\x97 Cancelled"                                                                                     };///< Console line when user cancels active toolchain.
    static constexpr const char* const consoleFooterRunning   { "Ctrl+C Cancel  \xe2\x94\x82  j/k Scroll  \xe2\x94\x82  / Search"                                            };///< Footer shortcut hint while running.
    static constexpr const char* const consoleFooterIdle      { "r Rerun  \xe2\x94\x82  j/k Scroll  \xe2\x94\x82  / Search  \xe2\x94\x82  q Quit"                            };///< Footer shortcut hint when idle with warnings or errors.
    static constexpr const char* const consoleTooSmall        { "Terminal too small"                                                                                         };///< Message painted when terminal is below minColumns x minRows.
    static constexpr const char* const consoleStatusSeparator { "\xe2\x94\x82"                                                                                               };///< Separator between working directory and diagnostic summary in TUI header.
    static constexpr const char* const consoleErrorsSuffix    { "errors,"                                                                                                    };///< Suffix after error count in TUI header.
    static constexpr const char* const consoleWarningsSuffix  { "warnings"                                                                                                   };///< Suffix after warning count in TUI header.
    static constexpr const char* const directoryMark          { "\xf0\x9f\x93\x81"                                                                                           };///< Folder prefix rendered before project name in the TUI header.
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace text
