# zadanie 1
zad1.exe: zad1.cpp 
	g++ -o zad1.exe zad1.cpp poiseuille.cpp 

zad1_run: zad1.exe
	zad1.exe

zad1_plot: zad1_run
	python plot_zad1.py
	del zad1.exe

plot1:
	python plot_zad1.py

# zadanie 2
zad2.exe: zad2.cpp 
	g++ -o zad2.exe zad2.cpp poiseuille.cpp 

zad2_run: zad2.exe
	zad2.exe

zad2_plot: zad2_run
	python plot_zad2.py
	del zad2.exe

plot2:
	python plot_zad2.py

# zadanie 3
zad3.exe: zad3.cpp 
	g++ -o zad3.exe zad3.cpp poiseuille.cpp 

zad3_run: zad3.exe
	zad3.exe

zad3_plot: zad3_run
	python plot_zad3.py
	del zad3.exe

plot3:
	python plot_zad3.py