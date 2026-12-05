#include "symbols.h"

namespace {

QStringList makeSymbolList()
{
    const QString characters = QString::fromUtf8(
        R"symbols(0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!"#$%&'()*+,-./:;ą<=>?@[\]^_`{|}~ÇÜéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖĊø£Ø˟ƒáíóúñÑ¿₯₰½₱¡«»ÁÂÀ©¢¥ãÃ¤ðÐÊËÈͼÍÎÏ¦ÌÓċßÔÒõÕµþÞÚÛÙýÝ¯ͽĀāĂăĄČčĎďĐđĒēĔĕĖėĘęĚěĜĝĞğĠġĢģĤĥĦħĨĩĪīĬĭĮįİĴĵĶķĸĹĺĻļĽľĿŀŁłŃńŅņŇňŉŊŋŌōŎŏŐőŒœŔŕŖŗŘřŚśŜŝŞşŠšŢţŤťŦŧŨũŪūŬŭŮůŰűŲųŴŵŶŷŸŹźŻżŽžΓƀƁƂƃΔƅƆƇƈƉƊƋƌΘƎƏƐƑƤƓƔƕƖƗƘƙƚƛƜƝƞƟƠơƢƣƥΞΠƨƩƪƫƬƭƮƯưƱƲƳƴƵƶΣƸƹƺƻΪΨƾƿΦǁǂΫǍǎǏǐǑǒǓǔǕǖǗǘǙǚǛǜǝǞǟǠǡǢǣǤǥǦǧǨǩǪǫǬǭǮǯǰǴǵǶǷǸǹǺǻǼǽǾǿȀȁȂȃȄȅȆȇȈȉȊȋȌȍȎȏȐȑȒȓȔȕȖȗȘșȚțάȝȞȟȠȡήέȤȥȦȧȨȩȪȫȬȭȮȯȰȱȲȳȴȵȷȸȹȺȻȼȽȾȿɀίɂɃɄɅɆɇɈɉɊɋɌɍɎɏɐΰɒɓɔɕɖɗɘəɚɛɜɝɞɟɠδɢβɤɥɦɧɨζηɫɬɭɮεɰɱɲɳɴɵɶɷɸɹɺɻɼɽɾɿʀʁʂʃʄʅʆʇʈʉʊθʌʍʎλʐʑʒʓκʕʖʗʘʙʚʛʜʝʞʟʠʡʢ₲₳ʮͻ₴₶₸₹₺₻₼₾₿μξπ∂∆∫▲►◄▼ͱ♀♂ͶͷςφψωϊϋόύώϏϐϑϔϕϖϗϘЌϚЊϝϞЉϠЃϢЄϤЋϦϧϪϫϬЂϮϯϰϴϵ϶ϷϸϻϼϽϾϿЀЁЍЎЏБГДЖЛПФЦЧШЩЪЭЮЯфѠѢѤѦѨѪѬѮѰѲѶѺѼѾѿҀ҂҈ҊҐҒҔҖҠҤҦҨҰҴҸҼӁӃӇӘӚӜӞӢӤӦӪӬӮӴӺӾԂԄԆԎԒԔԖԘԠԬԲԳԴԵՁԷԸԹԺԻԽԾԿՀՂՃՅՆՇՈՊՋՎՑՔՖբէըթխծկձճչջտվփ֍֏בש؆۝؉؊؏۞۩ᴂᴔᴝᴟᴥᵫᵯᵰᵺᶋ†‡‰‽₠₡₢₤₦₩₪€₮☺☻♠♣♥♦♪♫♯ⱥⱦⱷꜬꜵꜷꜺꜼꝊꝏꝔꝘꝙꝜꝞꝠꝢꝨꝭꝷꝽꝾꞗꞚꞜꞞꞠꞡꞢꞨꟿ⃝⌘⏀⏃⊕⊖⊗⊘⊞⊠⊿◉☀☁☂☃★☎☗⚽♻⚾❖✿〶〄〠৳※⏆⁂⇦⇧⇨⇩∀⊄⊅∮←↑→↓↔↖↗↘↙⇄⇅⇐⇒⇔〈〉⤴⤵♨⚠◊௹ↈↀ⸎⸿⸔⸕⸖Ꜷשׁ⌫÷⊡⊾⊛⌚⌛⌨⌦⌧⌬⌲⌸⌹⌺⌻⍃⍄⍒⍝⍫⍬⍯⍰⎈⎄⎅⎆⎙⏰⏣⏥♋♈♍♎♏♐♑♒♓♔♕♖♗♘♙♉♇♆♅♃☹☪☕☄☣☢☠☑☒☿⚑⚀⚁⚂⚃⚄⚅⚛⛄⛑⛪❎✥⛵⛲✉❡☊☋☈⚣⚢⚥⚖⛷⛟⛔⛺)symbols");

    QStringList symbols;
    const QVector<uint> codePoints = characters.toUcs4();
    symbols.reserve(codePoints.size());
    for (uint codePoint : codePoints) {
        const char32_t symbolCodePoint = static_cast<char32_t>(codePoint);
        symbols.append(QString::fromUcs4(&symbolCodePoint, 1));
    }
    return symbols;
}

} // namespace

const QStringList symbol = makeSymbolList();

std::optional<QString> get_symbol(int index)
{
    if (index < 0 || index >= symbol.size())
        return std::nullopt;
    return symbol.at(index);
}
