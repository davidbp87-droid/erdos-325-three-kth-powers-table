/* Erdős #325 finite table: f_{k,3}(B^k) = #{integers <= B^k that are
 * a sum of three nonnegative k-th powers}, and collision data for the
 * unordered triples 0 <= a <= b <= c <= B.
 *
 * k = 4,5,6: exact sums (uint64; 3*B^6 <= 3e18 for B <= 1000) of all
 *   admissible triples (sum <= B^k) are sorted; distinct count is
 *   f_{k,3}(B^k), run lengths give the representation-multiplicity
 *   histogram.
 * k = 7..12: sums are taken modulo M = 1000000007 * 1000000009.
 *   If all triple residues are distinct, the triple sums themselves
 *   are distinct, so f_{k,3}(B^k) equals the number of admissible
 *   triples (counted exactly with __int128 powers).  A residue
 *   collision would be reported, not silently accepted.
 *
 * Usage: ./triples325 BASE k [k ...]
 */
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;

static const uint64_t MOD = 1000000007ULL * 1000000009ULL;

int main(int argc, char** argv){
    if(argc < 3){ fprintf(stderr,"usage: %s BASE k [k ...]\n",argv[0]); return 1; }
    int B = atoi(argv[1]);
    size_t ntriples = (size_t)(B+3)*(B+2)*(B+1)/6;
    vector<uint64_t> sums;
    sums.reserve(ntriples);
    for(int ai=2; ai<argc; ai++){
        int k = atoi(argv[ai]);
        /* exact powers ( __int128; B<=1000, k<=12 => B^k <= 1e36 < 2^127 ) */
        vector<unsigned __int128> pw(B+1);
        for(int a=0;a<=B;a++){ unsigned __int128 v=1; for(int e=0;e<k;e++) v*=a; pw[a]=v; }
        unsigned __int128 limit = pw[B];
        vector<uint64_t> pwmod(B+1);
        for(int a=0;a<=B;a++){
            unsigned __int128 v=1;
            for(int e=0;e<k;e++) v=(v*a)%MOD;
            pwmod[a]=(uint64_t)v;
        }
        sums.clear();
        long long admissible = 0;
        if(k<=6){
            for(int a=0;a<=B;a++) for(int b=a;b<=B;b++){
                unsigned __int128 ab = pw[a]+pw[b];
                if(ab > limit) break;
                for(int c=b;c<=B;c++){
                    unsigned __int128 s = ab + pw[c];
                    if(s > limit) break;
                    admissible++;
                    sums.push_back((uint64_t)s);
                }
            }
        } else {
            for(int a=0;a<=B;a++) for(int b=a;b<=B;b++){
                unsigned __int128 ab = pw[a]+pw[b];
                uint64_t abm = pwmod[a]+pwmod[b]; if(abm>=MOD) abm-=MOD;
                for(int c=b;c<=B;c++){
                    if(ab + pw[c] <= limit) admissible++;
                    uint64_t r = abm + pwmod[c]; if(r>=MOD) r-=MOD;
                    sums.push_back(r);
                }
            }
        }
        sort(sums.begin(), sums.end());
        long long distinct=0, maxmult=0;
        long long hist[64]={0};
        uint64_t first_collision=0; int have_collision=0;
        for(size_t i=0;i<sums.size();){
            size_t j=i;
            while(j<sums.size() && sums[j]==sums[i]) j++;
            long long mult = (long long)(j-i);
            distinct++;
            if(mult>maxmult) maxmult=mult;
            if(mult<64) hist[mult]++;
            if(mult>1 && !have_collision){ have_collision=1; first_collision=sums[i]; }
            i=j;
        }
        printf("k=%d base=%d stored=%zu admissible=%lld distinct=%lld maxmult=%lld",
               k,B,sums.size(),admissible,distinct,maxmult);
        if(k<=6){
            printf(" f=%lld hist=",distinct);
            for(int m=1;m<64;m++) if(hist[m]) printf("%d:%lld ",m,hist[m]);
            if(have_collision) printf("first_collision_sum=%llu",(unsigned long long)first_collision);
        } else {
            printf(" residue_collisions=%lld f_if_distinct=%lld",
                   (long long)sums.size()-distinct, admissible);
        }
        printf("\n"); fflush(stdout);
    }
    return 0;
}
