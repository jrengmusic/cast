| name | fixture | command | stdin | exit |
| --- | --- | --- | --- | --- |
| cli-help |  | --help |  | 0 |
| cli-version |  | --version |  | 0 |
| cli-help-extra-flag |  | --help --bogus |  | 1 |
| cli-version-extra-flag |  | --version --bogus |  | 1 |
| cli-unknown-flag |  | --bogus |  | 1 |
| cli-manifest-missing |  | nofile.md |  | 1 |
| format-file | format-basic | --format t.md |  | 0 |
| format-line-wrap | format-paragraph | --format --line-wrap 40 para.md |  | 0 |
| format-hard-break | format-hard-break | --format --line-wrap 40 breaks.md |  | 0 |
| format-line-wrap-zero | format-paragraph | --format --line-wrap 0 para.md |  | 1 |
| format-in-place-file | format-paragraph | --format -i para.md |  | 0 |
| format-unknown-flag | format-paragraph | --format -x para.md |  | 1 |
| format-missing-style | format-paragraph | --format --style=file:none.md para.md |  | 1 |
| format-malformed-table | format-malformed | --format bad.md |  | 1 |
| format-missing-file |  | --format nofile.md |  | 1 |
| format-stdin |  | --format | table.md | 0 |
| format-stdin-in-place | | --format -i | table.md | 1 |
| tables-file | format-basic | --tables t.md |  | 0 |
| tables-malformed-table | format-malformed | --tables bad.md |  | 1 |
| tables-missing-file |  | --tables nofile.md |  | 1 |
| binary-default | binary-inputs | --binary out first.bin second.bin |  | 0 |
| binary-namespace-header | binary-inputs | --binary out --namespace=TestData --header=TestData.h first.bin |  | 0 |
| binary-no-args |  | --binary |  | 1 |
| icon-icns | icon | --icon out.icns icon.png |  | 0 |
| icon-ico | icon | --icon out.ico icon.png |  | 0 |
| icon-extension | icon | --icon out.png icon.png |  | 1 |
| icon-missing | icon | --icon out.icns absent.png |  | 1 |
| icon-arguments | icon | --icon out.icns |  | 1 |
| icon-not-square | icon | --icon out.icns wide.png |  | 1 |
| pack-zip | pack-items | --pack out.zip item.txt |  | 0 |
| pack-zip-background | pack-items | --pack out.zip --background=bg.png item.txt |  | 1 |
| pack-link-before-item | pack-items | --pack out.zip --link=x=y item.txt |  | 1 |
| pack-missing-item | pack-items | --pack out.zip nothing.txt |  | 1 |
| pack-unknown-extension | pack-items | --pack out.tar item.txt |  | 1 |
| pack-no-args |  | --pack |  | 1 |
| sync-one-root |  | --sync onlyone |  | 1 |
| pack-dmg | pack-items | --pack out.dmg item.txt --link=Apps=/Applications |  | 0 |
| format-crlf | format-crlf | --format crlf.md |  | 0 |
| format-lone-cr | format-lone-cr | --format -i lone-cr.md |  | 0 |
| format-bom-utf8 | format-bom-utf8 | --format bom.md |  | 0 |
| format-utf16-le | format-utf16 | --format le.md |  | 0 |
| format-utf16-be | format-utf16 | --format be.md |  | 0 |
| format-windows-1252 | format-windows-1252 | --format cp1252.md |  | 0 |
| generate-crlf-region | generate-crlf-region | spell.md |  | 0 |
| pack-zip-nested | pack-nested | --pack out.zip tree |  | 0 |
| pack-zip-link | pack-items | --pack out.zip item.txt --link=Docs=/Applications |  | 0 |
| pack-dmg-layout | pack-items | --pack out.dmg --icon-size=96 --bundle-column=140 --link-column=420 --first-row=90 --row-spacing=110 --window-left=120 --window-top=130 --background=bg.png item.txt --link=Apps=/Applications |  | 0 |
| sync-nested | sync-nested | --sync src dst |  | 1 |
| sync-unreadable-file | sync-unreadable-file | --sync src dst |  | 1 |
| sync-empty-file | sync-empty-file | --sync src dst |  | 0 |
| lane-debug | live | dev/whatdbg/cast/spell.md --debug |  | 0 |
| sync-synthetic | sync-clean | --sync src dst |  | 0 |
| live-caroline | live | dev/caroline/cast/spell.md |  | 0 |
| live-cast | live | dev/cast/cast/spell.md |  | 0 |
| live-cast-bundle | live | dev/cast/test/bundle/cast/spell.md |  | 0 |
| live-end | live | dev/end/cast/spell.md |  | 0 |
| live-eve | live | dev/eve/cast/spell.md |  | 0 |
| live-eve-cygwinpty | live | dev/eve/cygwinPTY/cast/spell.md |  | 0 |
| live-ggwp | live | dev/ggwp/cast/spell.md |  | 0 |
| live-jam | live | dev/jam/cast/spell.md |  | 0 |
| live-ling | live | dev/ling/cast/spell.md |  | 0 |
| live-ling-page | live | dev/ling/language/page/cast/spell.md |  | 0 |
| live-saw | live | dev/saw/cast/spell.md |  | 0 |
| live-scout | live | dev/scout/cast/spell.md |  | 0 |
| live-stamp | live | dev/stamp/cast/spell.md |  | 0 |
| live-tit | live | dev/tit/cast/spell.md |  | 0 |
| live-whatdbg | live | dev/whatdbg/cast/spell.md |  | 0 |
| live-whatdbg-liblldb | live | dev/whatdbg/liblldb/cast/spell.md |  | 0 |
| live-archetype-app | live | dev/archetype/app/cast/spell.md |  | 0 |
| live-archetype-cli | live | dev/archetype/cli/cast/spell.md |  | 0 |
| live-archetype-plugin | live | dev/archetype/plugin/cast/spell.md |  | 0 |
| live-archetype-plugin-only | live | dev/archetype/plugin-only/cast/spell.md |  | 0 |
| live-js-conformance | live | dev/js/conformance/cast/spell.md |  | 0 |
| live-kuassa-user-modules | live | kuassa/user_modules/cast/spell.md |  | 1 |
| live-kuassa-filter-strip | live | kuassa/jreng-filter-strip/cast/spell.md |  | 1 |
| fatal-missing-alias | fatal-missing-alias | spell.md |  | 1 |
| fatal-dup-alias | fatal-dup-alias | spell.md |  | 1 |
| fatal-missing-index-file | fatal-missing-index-file | spell.md |  | 1 |
| fatal-missing-table | fatal-missing-table | spell.md |  | 1 |
| fatal-format-adj | fatal-format-adj | spell.md |  | 1 |
| fatal-unknown-format | fatal-unknown-format | spell.md |  | 1 |
| fatal-dup-id | fatal-dup-id | spell.md |  | 1 |
| fatal-missing-fence | fatal-missing-fence | spell.md |  | 1 |
| fatal-bad-fence-prefix | fatal-bad-fence-prefix | spell.md |  | 1 |
| fatal-unknown-token | fatal-unknown-token | spell.md |  | 1 |
| fatal-map-no-value | fatal-map-no-value | spell.md |  | 1 |
| fatal-unknown-lane | fatal-unknown-lane | spell.md --nolane |  | 1 |
| fatal-missing-region | fatal-missing-region | spell.md |  | 1 |
| fatal-unpaired-region | fatal-unpaired-region | spell.md |  | 1 |
| fatal-bad-style | fatal-bad-style | --format --style=file:.cast-format spell.md |  | 1 |
