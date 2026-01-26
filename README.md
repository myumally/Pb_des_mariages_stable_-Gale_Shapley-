
# Comment tester le projet
```bash
g++ -std=c++17 -Wall -Wextra test.cpp -o test
./test

pandoc repport.md -o rapport.pdf --from markdown --template eisvogel --listings   
```