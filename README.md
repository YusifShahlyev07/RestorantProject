| `Ingredient` | Anbardakı bir məhsulu saxlayır: ad, ümumi miqdar (kq), qiymət. Məsələn: pendir, 50 kq, 5 AZN. |
| `Storage` | Anbardır. Bütün `Ingredient`-ləri saxlayır, miqdarı azaldır, qiyməti dəyişir, fayla yazır və fayldan oxuyur. |
| `FoodIngredient` | Yeməyin tərkibindəki bir məhsulu göstərir: məhsulun adı və yeməkdə nə qədər işləndiyi. Məsələn: pendir, 0.2 kq. |
| `Food` | Bir yeməkdir: ad, qiymət və tərkibi (`FoodIngredient`-lərin siyahısı). |
| `Menu` | Bütün yeməkləri saxlayır. Yemək əlavə etmək, silmək, adını/qiymətini dəyişmək, tərkib əlavə etmək əməliyyatlarını edir. |
| `User` | İstifadəçi: username, password, balans. |
| `CartItem` | Səbətdəki bir sətir: yeməyin adı və sayı. Məsələn: 2 dənə pizza. |
| `Cart` | İstifadəçinin səbəti. Ümumi məbləği hesablayır, anbarda məhsulun kifayət edib-etmədiyini yoxlayır və `CheckOut` edir. |
| `Restorant` | Əsas class. Büdcəni, istifadəçiləri idarə edir, qeydiyyat/giriş edir, anbara məhsul alır. |

`Ingredient` anbardakı məhsuldur (ümumi miqdar və qiyməti var). Yemək isə bu məhsulun
yalnız bir hissəsini işlədir (məsələn, pizzaya 0.2 kq pendir gedir).

Əgər `Food` birbaşa `Ingredient` saxlasaydı, eyni məhsulun məlumatı iki yerdə təkrar olunardı
və qiymət və ya miqdar dəyişəndə uyğunsuzluq yaranardı.

Buna görə `FoodIngredient` yalnız iki şey saxlayır: **anbardakı məhsulun adı** və
**yeməkdə işlənən miqdar**. Real məlumat (qalıq miqdar, qiymət) həmişə yalnız
`Storage`-də qalır. Sifariş zamanı `Storage` adına görə məhsulu tapıb miqdarı azaldır.

| Xarici class | Daxili class |
|--------------|--------------|------|
| `Storage` | `Ingredient` |
| `Food` | `FoodIngredient` | Yeməyin tərkibi yalnız həmin yeməyə aiddir. Yemək silinəndə tərkibi də silinir. |
| `Menu` | `Food` |
| `Cart` | `CartItem` | Səbət elementləri səbətə aiddir. `CheckOut`-dan sonra səbət təmizlənir. |
| `Restorant` | `User` |

## Fayllarda saxlama

`storage.txt` (anbar), `menu.txt` (menyu), `users.txt` (istifadəçilər), `budget.txt` (büdcə).
