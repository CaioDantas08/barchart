# Introduction

<!-- TODO -->
Breve descrição do projeto.

# Author(s)

<!-- TODO -->
Indique o nome do autor e email.
Caio Dantas Martins
caiowillame08@gmail.com
Miguel Rusch Rodrigues
miguel.rusch.r@gmail.com

# Problems found or limitations

<!-- TODO -->
Lista aqui os problemas encontrados (se houve algum) e as
possíveis limitações do programa.

A maior limitacao é que ele precisa de um arquivo com a formatacao certa, outra limitaca é a falta
de ajustar o tamanho do grafico como um todo por exemplo se a tela for menor do que o esperado pode
acabar causando bugs visuais. 

# Grading

<!-- TODO -->
Preencha os itens que você implementou, indicando qual a nota esperada para cada item.


Item     | Valor máximo   | Valor esperado
-------- | :-----: | :-----:
Read, validate, and process command line arguments | 5 | 5
Program runs with default values, if no options are provided | 5 | 5
Read the input data file and store the information in memory    | 10 | 10
Display a summary of the data read from the input file _before_ the animation starts | 5 | 5
Display a summary of the running options (set by the user or default values) _before_ the animation starts | 5 | 5
The project contains at least two classes | 10 | 10
Create individual bar charts containing all data items for a single date | 10 | 10
Run the bar chart animation at the correct speed | 10  | 10
The bar chart anatomy is complete and correct | 30 | 25
Program handles errors properly | 10 | 10

# Compiling and Runnig

<!-- TODO -->
Indique aqui como compilar e executar seu programa.
Para compilar: g++ -std=c++17 bcram.h charItens.h database.h main.cpp -o bcr 
Para executar: ../bcr -b 12 -f 100 ./bcr_dataset/data/"filename".txt