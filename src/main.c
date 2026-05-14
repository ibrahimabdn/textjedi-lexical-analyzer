#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Projede istenen keyword'ler
const char *keywords[] = {
    "new", "int", "text", "size", "subs", "locate", "insert",
    "override", "read", "write", "from", "to", "input",
    "output", "asText", "asString"};
const int num_keywords = 16;

// Gelen kelime keyword mu diye kontrol etme fonksiyonu
int is_keyword(const char *word)
{
    for (int i = 0; i < num_keywords; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char *argv[])
{
    // Arguman sayisi kontrolu
    if (argc != 2)
    {
        printf("Hata! Lutfen la <dosya_adi> seklinde calistirin.\n");
        return 1;
    }

    char *base_name = argv[1];
    char input_filename[256];
    char output_filename[256];

    // Dosya isimlerini olusturuyoruz
    snprintf(input_filename, sizeof(input_filename), "%s.tj", base_name);
    snprintf(output_filename, sizeof(output_filename), "%s.lx", base_name);

    FILE *infile = fopen(input_filename, "r");
    if (infile == NULL)
    {
        printf("Hata: %s dosyasi acilamadi!\n", input_filename);
        return 1;
    }

    FILE *outfile = fopen(output_filename, "w");
    if (outfile == NULL)
    {
        printf("Hata: %s dosyasi olusturulamadi!\n", output_filename);
        fclose(infile);
        return 1;
    }

    int ch;
    while ((ch = fgetc(infile)) != EOF)
    {

        // Bosluklari vs atla
        if (isspace(ch))
        {
            continue;
        }

        // Noktali virgul (End of line mark)
        if (ch == ';')
        {
            fprintf(outfile, "EndOfLine\n");
            continue;
        }

        // Parantezler ornek ciktida var, onlari da yakalayalim
        if (ch == '(')
        {
            fprintf(outfile, "OpenParanthesis\n");
            continue;
        }
        if (ch == ')')
        {
            fprintf(outfile, "CloseParanthesis\n");
            continue;
        }

        // Operatorler: +, -, :=
        if (ch == '+')
        {
            fprintf(outfile, "Operator(+)\n");
            continue;
        }
        if (ch == '-')
        {
            fprintf(outfile, "Operator(-)\n");
            continue;
        }
        if (ch == ':')
        {
            int next_ch = fgetc(infile);
            if (next_ch == '=')
            {
                fprintf(outfile, "Operator(:=)\n");
            }
            else
            {
                ungetc(next_ch, infile);
            }
            continue;
        }

        // Yorum satiri kontrolu /* ... */
        if (ch == '/')
        {
            int next_ch = fgetc(infile);
            if (next_ch == '*')
            {
                int comment_closed = 0;
                int c1 = fgetc(infile);
                if (c1 != EOF)
                {
                    int c2 = fgetc(infile);
                    while (c2 != EOF)
                    {
                        if (c1 == '*' && c2 == '/')
                        {
                            comment_closed = 1;
                            break;
                        }
                        c1 = c2;
                        c2 = fgetc(infile);
                    }
                }

                // HATA: Kapatilmamis yorum (Big lexeme is just left open)
                if (!comment_closed)
                {
                    printf("Hata: Kapatilmamis yorum satiri bulundu!\n");
                }
                continue;
            }
            else
            {
                ungetc(next_ch, infile);
                continue;
            }
        }

        // String Sabitleri "..."
        if (ch == '"')
        {
            int string_closed = 0;
            fprintf(outfile, "StringConst(\"");

            int str_ch;
            while ((str_ch = fgetc(infile)) != EOF)
            {
                if (str_ch == '"')
                {
                    string_closed = 1;
                    break;
                }
                fprintf(outfile, "%c", str_ch);
            }
            fprintf(outfile, "\")\n");

            // HATA: Kapatilmamis string
            if (!string_closed)
            {
                printf("Hata: Kapatilmamis string sabiti bulundu!\n");
            }
            continue;
        }

        // Tamsayi sabitleri (Sadece sifir veya pozitif)
        if (isdigit(ch))
        {
            char int_buffer[50];
            int i = 0;
            int_buffer[i++] = ch;

            int next_ch = fgetc(infile);
            while (next_ch != EOF && isdigit(next_ch))
            {
                if (i < 49)
                {
                    int_buffer[i++] = next_ch;
                }
                next_ch = fgetc(infile);
            }
            int_buffer[i] = '\0';

            if (next_ch != EOF)
            {
                ungetc(next_ch, infile);
            }

            fprintf(outfile, "IntConst(%s)\n", int_buffer);
            continue;
        }

        // Identifier veya Keyword
        if (isalpha(ch))
        {
            char id_buffer[100];
            int i = 0;
            id_buffer[i++] = ch;

            int next_ch = fgetc(infile);
            // Harf, rakam veya alt cizgi olabilir
            while (next_ch != EOF && (isalnum(next_ch) || next_ch == '_'))
            {
                if (i < 99)
                {
                    id_buffer[i++] = next_ch;
                }
                next_ch = fgetc(infile);
            }
            id_buffer[i] = '\0';

            if (next_ch != EOF)
            {
                ungetc(next_ch, infile);
            }

            // HATA: Identifier 30 karakteri gecemez
            if (strlen(id_buffer) > 30)
            {
                printf("Hata: Identifier boyutu 30 karakteri asti! -> %s\n", id_buffer);
            }
            else
            {
                if (is_keyword(id_buffer))
                {
                    fprintf(outfile, "Keyword(%s)\n", id_buffer);
                }
                else
                {
                    fprintf(outfile, "Identifier(%s)\n", id_buffer);
                }
            }
            continue;
        }
    }

    fclose(infile);
    fclose(outfile);

    printf("Islem tamam. Cikti dosyasi hazir.\n");

    return 0;
}