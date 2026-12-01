namespace ant {
    class Ant {
        public:
            Ant() {};
            Ant(int lifeTime, int TimeBeforeDeath) : lifeTime(lifeTime), TimeBeforeDeath(TimeBeforeDeath) {};
            void move();
            void returnToNest();

        private: 
            //Case[] memory;
            int lifeTime;
            int TimeBeforeDeath;
            
    };
}
