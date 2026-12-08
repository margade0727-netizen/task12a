#include "search.h"

/* TODO 1: KMP-ийн DFA хүснэгтийг байгуул.
 *
 * Хүснэгт нь нэг хэмжээст массив: dfa[c*m+j]. Эхлээд 0 төлөвийн
 * шилжилтүүдийг тогтооно. Дараагийн төлөвүүдэд өмнөх мэдээллийг ашиглана.
 * Бүтэн match-ийн дараах restart төлөвийг мөн буцаах шаардлагатай.
 * Зорилт: O(256*m) хугацаа. Санах ойг дуудагч олгосон байна.
 */
void kmp_build_dfa(const unsigned char *pattern, size_t m, size_t *dfa,
                   size_t *restart)
{
    for (size_t c = 0; c < KMP_ALPHABET; ++c)
        for (size_t j = 0; j < m; ++j)
            dfa[c * m + j] = 0;

    *restart = 0;
    /* TODO: дээрх эхлүүлэлтийг гүйцээ. */
    dfa[pattern[0] * m + 0] = 1;
    //pattern[0] || ehnii oron taarval state 1;
    size_t x = 0;
    //x var == shadow state; || faildchul heden char urtaar dragin ehlelee hiihe ilerhiilne
    for (size_t j = 1; j < m; ++j) { //patternii urt || m udaa loopleed
        for (size_t c = 0; c < KMP_ALPHABET; ++c) { //bolomjit 250 chartai tulgana
            dfa[c * m + j] = dfa[c * m + x]; //dfa[pattern[0] * m + 0] = 1;-iin achaar taarval state
            //1 bolood busad ni 0 hevere huulagdah ystoi.
        }
        
        dfa[pattern[j] * m + j] = j + 1; //j ni odoogin state buyu heden char taarsnig ni ilerhiilne


        x = dfa[pattern[j] * m + x];
    }
    *restart = x;
}
/* TODO 2: DFA ашиглан бүх олдцыг хай.
 *
 * - search.h дахь оролт болон буцаах утгын гэрээг мөрдөнө.
 * - DFA-ийн хэмжээг тооцохдоо size_t overflow-ийг шалгана.
 * - Текстийг зүүнээс баруун тийш нэг удаа уншина.
 * - Бүтэн match бүрт emit(start, context) дуудна; дараа нь restart
 *   төлөвөөс үргэлжлүүлж, давхцсан match-ийг алгасахгүй.
 * - Бүх буцах зам дээр өөрийн олгосон санах ойг чөлөөлнө.
 *
 * Бэлтгэл + хайлт: O(256*m+n), emit-ийн өөрийн ажлыг оруулаагүй.
 * Нэмэлт санах ой: O(256*m).
 * main() аль хэдийн -i сонголтын нормчлолыг хийсэн байна.
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
// input tailbaaaaaar:                 : dumbass ...
// const unsigned char *text -- haih gej bui undsen text/string
// size_t n -- undsen text-iin urt (number of characters/bytes)
// const unsigned char *pattern -- text dotor haih gej bui pattern/string
// size_t m -- pattern-iin urt (number of characters/bytes)
// match_fn emit -- pattern oldoh burd duudah callback function
// void *context -- emit callback function-d nemelt medeelel/data damjuulah pointer
{
    if (text == NULL || text == NULL || pattern == NULL || n == 0 || 
        emit == NULL){
        return SEARCH_BAD_ARGUMENT; //SEARCH_BAD_ARGUMENT = 2;
    }
    if (m < n){
        return SEARCH_NOT_IMPLEMENTED; // SEARCH_NOT_IMPLEMENTED == 4;
    }
    //if (n < m){
    //    return SEARCH_OK; //SEARCH_OK == 0,
    //}

    //size_t *dfa = size_t *dfa = malloc(256 * m * sizeof(*dfa));
    size_t *dfa = malloc(KMP_ALPHABET * m * sizeof(*dfa));
    size_t state = 0;
    size_t restart = NULL;    
    kmp_build_dfa(pattern, m, dfa, &restart);

    for (size_t i = 0; i < n; ++i) {
        if (state == m - 1 && text[i] == pattern[m - 1]) {
            if (emit(i + 1 - m, context) != 0) {
                break;
            }
            state = restart;
        } else {
            state = dfa[(size_t)text[i] * m + state];
        }
    }
}
