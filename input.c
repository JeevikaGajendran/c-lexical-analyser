int main() 
{
    int a = 10, b = 20;
    float avg;
    char grade = 'A';

    /* find the average
       of two numbers */
    avg = (a + b) / 2.0;

    if (avg >= 15 && a != b) {
        printf("Average is high");
    } else {
        a++;
    }

    return 0;
}
