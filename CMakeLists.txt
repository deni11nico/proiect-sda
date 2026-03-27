cmake_minimum_required(VERSION 3.21)
project(ATM) 
add_executable(ATM main.cpp Collection.h Collection.tpp Iterator.h Iterator.tpp 
               TranzactieMultime.h TranzactieMultime.tpp IteratorMultime.h IteratorMultime.tpp 
               Atm.cpp Atm.h Menu.cpp Menu.h Tranzactie.cpp Tranzactie.h)