#include <stdio.h>
#include <string.h>
#include <locale.h>

int main() {
    // 1. ЛОКАЛІЗАЦІЯ
    // Дозволяє програмі правильно відображати українські літери в консолі.
    setlocale(LC_ALL, "uk_UA.UTF-8");

    char str[1000]; // Масив для зберігання введеного тексту
    printf("Введіть текстовий рядок: ");
    
    // 2. ВВЕДЕННЯ ДАНИХ
    // fgets зчитує весь рядок (включаючи пробіли) до натискання Enter.
    // stdin означає "стандартний потік введення" (клавіатура).
    fgets(str, sizeof(str), stdin);

    // --- ЧАСТИНА А: Робота з символами ---
    
    // strchr шукає ПЕРШЕ входження символу ':' у рядку.
    // Вона повертає вказівник (адресу) на це місце в пам'яті.
    char *colon_ptr = strchr(str, ':');
    
    printf("\nа) Результат після ':': ");
    if (colon_ptr != NULL) {
        // Якщо знайшли ':', виводимо все, починаючи з наступного символу (адреса + 1).
        printf("%s", colon_ptr + 1);
    } else {
        printf("Двокрапка відсутня.");
    }

    // --- ЧАСТИНА Б: Логіка підрахунку речень ---
    
    int odd_sentence_count = 0; // Лічильник речень
    char temp_str[1000];
    strcpy(temp_str, str); // Копіюємо рядок, бо strtok_r змінює оригінал

    char *sentence_context; // Допоміжна змінна для збереження стану strtok_r
    
    // РОЗБИТТЯ НА РЕЧЕННЯ:
    // Шукаємо знаки '.', '!', '?' як роздільники.
    char *sentence = strtok_r(temp_str, ".!?", &sentence_context);

    while (sentence != NULL) {
        int word_count = 0;
        char sentence_copy[1000];
        strcpy(sentence_copy, sentence); // Копіюємо окреме речення
        
        char *word_context;
        // РОЗБИТТЯ РЕЧЕННЯ НА СЛОВА:
        // Роздільниками вважаємо пробіли, коми та символи переносу рядка.
        char *word = strtok_r(sentence_copy, " \t\n\r,", &word_context);
        
        while (word != NULL) {
            word_count++; // Якщо знайшли слово, збільшуємо лічильник
            word = strtok_r(NULL, " \t\n\r,", &word_context);
        }

        // ПЕРЕВІРКА НА НЕПАРНІСТЬ:
        // Оператор % (остача від ділення). Якщо остача від ділення на 2 не 0 — число непарне.
        if (word_count > 0 && word_count % 2 != 0) {
            odd_sentence_count++;
        }
        
        // Переходимо до наступного речення
        sentence = strtok_r(NULL, ".!?", &sentence_context);
    }

    printf("б) Речень з непарною кількістю слів: %d\n", odd_sentence_count);

    // --- ЗАВЕРШЕННЯ ---
    printf("\nНатисніть Enter для виходу...");
    fflush(stdout); // Примусово виводимо текст з буфера на екран
    getchar();      // Чекаємо реакції користувача
    return 0;       // Повертаємо 0 — сигнал успішного завершення програми
}