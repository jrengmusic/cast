#include "TemplateDocument.h"

TemplateDocument::TemplateDocument (const Model& model)
{
    for (auto* indexRow : model.getTableRows (Id::index))
    {
        const auto symbol { model.getTableValue (*indexRow, Id::symbol) };

        if (juce::File::createFileWithoutCheckingPath (symbol.toJuceString()).hasFileExtension (Extensions::cast))
        {
            if (const auto document { jam::MarkdownDocument::parse (jam::String { model.getFile (symbol).loadFileAsString() }, symbol) }; document != nullptr)
            {
                documents.emplace (symbol, std::move (*document));

                for (auto* block : *documents.at (symbol).getRoot())
                    if (block->contains (Id::type)
                        and *block->get<int> (Id::type) == map::BlockType::codeBlock)
                        addStamps (*block);
            }
        }
    }
}

const TemplateDocument::Element* TemplateDocument::getCodeBlock (const Element& line) const
{
    return documents.at (*line.get<jam::String> (Id::templatePath))
        .getCodeBlock (jam::Identifier (line.get<jam::String> (Id::info)->c_str()));
}

const TemplateDocument::Element* TemplateDocument::getCodeBlock (const jam::String& templatePath, const jam::Identifier& fence) const
{
    return documents.at (templatePath).getCodeBlock (fence);
}

const jam::String& TemplateDocument::getBlockValue (const Model& model, const Element& row, const jam::String& address) const
{
    const auto templatePath { model.getValue (row, jam::String::getPreColon (address).trim()) };
    const auto fence { jam::String::getPostColon (address).trim() };

    return *getCodeBlock (templatePath, jam::Identifier (fence.c_str()))->get<jam::String> (Id::value);
}

jam::String TemplateDocument::getValue (const Model& model, const Element& row, const jam::String& value) const
{
    if (model.isShape (row, value))
        return getBlockValue (model, row, value);

    if (Model::isAddress (value))
        return model.getValue (row, value);

    return value;
}

jam::Strings TemplateDocument::getMarkers (const jam::String& text)
{
    jam::Strings interiors;
    auto remaining { text };

    while (remaining.contains (Id::tripleColon))
    {
        remaining = jam::String::from (remaining, Id::tripleColon, false);

        if (not remaining.contains (Id::tripleColon))
            break;

        interiors.add (jam::String::upTo (remaining, Id::tripleColon, false));
        remaining = jam::String::from (remaining, Id::tripleColon, false);
    }

    return interiors;
}

void TemplateDocument::addStamps (Element& block)
{
    static const auto bannerMarker { Model::getReservedName (Id::banner) };

    const auto blockText { getDatedText (block.getAllSubText(), getDate()) };
    block.add<jam::String> (Id::value, blockText);
    jam::Document::Identifiers names;

    for (const auto& interior : getMarkers (blockText))
    {
        const auto markerName { jam::Identifier (jam::String::toValidId (interior).c_str()) };

        if (markerName != bannerMarker)
            names.add (markerName);
    }

    block.add<jam::Document::Identifiers> (Id::placeholder, std::move (names));
}

const std::tm& TemplateDocument::getDate() noexcept
{
    static const std::tm date { [] () noexcept
    {
        const auto now { std::time (nullptr) };
        std::tm utc {};

       #if JUCE_WINDOWS
        [[maybe_unused]] const auto isConverted { gmtime_s (&utc, &now) == 0 };
       #else
        [[maybe_unused]] const auto isConverted { gmtime_r (&now, &utc) != nullptr };
       #endif

        jassert (isConverted);

        return utc;
    }() };

    return date;
}

const jam::String& TemplateDocument::getDatePrefix()
{
    static const jam::String datePrefix { jam::String::charToString (Chars::openBracket)
                                          + Id::date.toStringView()
                                          + jam::String::charToString (Chars::colon) };

    return datePrefix;
}

bool TemplateDocument::isDateMarker (const jam::String& interior)
{
    return interior.startsWith (getDatePrefix()) and interior.endsWith (static_cast<char> (Chars::closeBracket));
}

jam::String TemplateDocument::getDateField (const std::tm& date, const char* conversion)
{
    static constexpr int fieldCapacity { 8 };

    std::array<char, fieldCapacity> field {};
    std::strftime (field.data(), field.size(), conversion, &date);

    return jam::String { field.data() };
}

jam::String TemplateDocument::getDateValue (const jam::String& interior, const std::tm& date)
{
    static constexpr std::array datePatterns { std::pair { "yyyy", "%Y" },
                                               std::pair { "yy", "%y" },
                                               std::pair { "mm", "%m" },
                                               std::pair { "dd", "%d" } };

    auto value { interior.from (getDatePrefix(), false)
                     .upToLast (jam::String::charToString (Chars::closeBracket), false) };

    for (const auto& [pattern, conversion] : datePatterns)
        value = value.replace (pattern, getDateField (date, conversion));

    return value;
}

jam::String TemplateDocument::getDatedText (const jam::String& text, const std::tm& date)
{
    auto datedText { text };

    for (const auto& interior : getMarkers (text))
        if (isDateMarker (interior))
            datedText = jam::String::replacePlaceholder (datedText, interior, getDateValue (interior, date));

    return datedText;
}
