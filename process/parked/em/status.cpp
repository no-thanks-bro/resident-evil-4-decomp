/* MATCH, all three: ready for src/em.cpp */
void cEm::setStatus(EM_STATUS no)
{
    status |= 1 << no;
}

void cEm::clearStatus(EM_STATUS no)
{
    status &= ~(1 << no);
}

int cEm::checkStatus(EM_STATUS no)
{
    return status & (1 << no);
}
